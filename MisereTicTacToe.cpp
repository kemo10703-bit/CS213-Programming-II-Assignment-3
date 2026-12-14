#include "MisereTicTacToe.h"

// Nobody can win directly; the engine gets the winner from is_lose().
bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return XOBoard::is_win(player);   // three in a row
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

// Score of the position for the player whose turn it is.
int MisereAIPlayer::negamax(bgf::Board<char>& board, char turn, int alpha, int beta) const {
    char other = (turn == 'X') ? 'O' : 'X';
    bgf::Player<char> previous("previous", other, bgf::PlayerType::AI);

    if (board.is_lose(previous)) return 10 - board.get_n_moves() + 1;
    if (board.is_draw(previous)) return 0;

    int best = -100;
    for (const auto& move : board.get_valid_moves(turn)) {
        board.update_board(move);
        int score = -negamax(board, other, -beta, -alpha);
        board.undo_move(move);

        if (score > best) best = score;
        if (best > alpha) alpha = best;
        if (alpha >= beta) break;
    }
    return best;
}

std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;
    auto board = boardPtr->clone();
    char other = (symbol == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> best_move;
    int best = -100;
    for (const auto& move : board->get_valid_moves(symbol)) {
        board->update_board(move);
        int score = -negamax(*board, other, -100, 100);
        board->undo_move(move);

        if (score > best) {
            best = score;
            best_move = move;
        }
    }
    return best_move;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        switch (prompt_player_type(label)) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MisereAIPlayer>(name, symbol);
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return { create("Player X", 'X'), create("Player O", 'O') };
}
