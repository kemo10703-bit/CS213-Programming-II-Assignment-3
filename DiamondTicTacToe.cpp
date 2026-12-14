#include "DiamondTicTacToe.h"
#include <cstdlib>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, OUTSIDE) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (is_playable(i, j)) board[i][j] = EMPTY;
}

// A cell is inside the diamond if it is at most 2 steps from the center.
bool DiamondBoard::is_playable(int x, int y) {
    return std::abs(x - 2) + std::abs(y - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != EMPTY) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || !is_playable(x, y) || board[x][y] == EMPTY) return false;

    board[x][y] = EMPTY;
    --n_moves;
    return true;
}

// True if the symbol has `length` consecutive marks in direction (dx, dy).
bool DiamondBoard::has_line(char symbol, int dx, int dy, int length) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            int count = 0;
            while (count < length
                && in_bounds(i + count * dx, j + count * dy)
                && board[i + count * dx][j + count * dy] == symbol) {
                ++count;
            }
            if (count == length) return true;
        }
    }
    return false;
}

// Lines in different directions can share at most one cell, as the rules require.
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    static constexpr int DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    char s = player.get_symbol();

    for (int a = 0; a < 4; ++a) {
        if (!has_line(s, DIRS[a][0], DIRS[a][1], 4)) continue;
        for (int b = 0; b < 4; ++b) {
            if (a != b && has_line(s, DIRS[b][0], DIRS[b][1], 3)) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == EMPTY) moves.emplace_back(i, j, symbol);
    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

// Rewards open windows of 3 and 4 cells that already hold some of our marks.
int DiamondAIPlayer::evaluate(const bgf::Board<char>& board, char turn) const {
    static constexpr int DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int score = 0;

    for (const auto& d : DIRS) {
        for (int length = 3; length <= 4; ++length) {
            for (int i = 0; i < board.get_rows(); ++i) {
                for (int j = 0; j < board.get_columns(); ++j) {
                    int mine = 0, theirs = 0, k = 0;
                    for (; k < length; ++k) {
                        int x = i + k * d[0], y = j + k * d[1];
                        if (!board.in_bounds(x, y) || board.get_cell(x, y) == DiamondBoard::OUTSIDE) break;
                        if (board.get_cell(x, y) == turn) ++mine;
                        else if (board.get_cell(x, y) != DiamondBoard::EMPTY) ++theirs;
                    }
                    if (k < length) continue;
                    int weight = (length == 4) ? 3 : 1;
                    if (theirs == 0) score += weight * mine * mine;
                    if (mine == 0) score -= weight * theirs * theirs;
                }
            }
        }
    }
    return score;
}

int DiamondAIPlayer::negamax(bgf::Board<char>& board, char turn, int depth, int alpha, int beta) const {
    char other = (turn == 'X') ? 'O' : 'X';
    bgf::Player<char> previous("previous", other, bgf::PlayerType::AI);

    if (board.is_win(previous)) return -(WIN_SCORE + depth);   // faster wins score higher
    if (board.is_draw(previous)) return 0;
    if (depth == 0) return evaluate(board, turn);

    for (const auto& move : board.get_valid_moves(turn)) {
        board.update_board(move);
        int score = -negamax(board, other, depth - 1, -beta, -alpha);
        board.undo_move(move);

        if (score > alpha) alpha = score;
        if (alpha >= beta) break;
    }
    return alpha;
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;
    auto board = boardPtr->clone();
    char other = (symbol == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> best_move;
    int best = std::numeric_limits<int>::min() + 1;
    for (const auto& move : board->get_valid_moves(symbol)) {
        board->update_board(move);
        int score = -negamax(*board, other, DEPTH - 1,
                             -2 * WIN_SCORE, 2 * WIN_SCORE);
        board->undo_move(move);

        if (score > best) {
            best = score;
            best_move = move;
        }
    }
    return best_move;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        switch (prompt_player_type(label)) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return { create("Player X", 'X'), create("Player O", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column of a '.' cell (0 to 4): ";
    if (!(std::cin >> x >> y)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
