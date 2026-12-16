#include "SmartAI4x4.h"
#include <algorithm>
#include <limits>

SmartAI4x4::SmartAI4x4(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
    max_depth(depth),
    opp_symbol(symbol == 'X' ? 'O' : 'X') {
}

int SmartAI4x4::evaluate(const TicTacToe4x4& b, int depth) const {
    bgf::Player<char> self_p("ai", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("opp", opp_symbol, bgf::PlayerType::AI);

    if (b.is_win(self_p)) return 1000 - depth;
    if (b.is_win(opp_p)) return -1000 + depth;
    if (b.is_draw(self_p)) return 0;

    int score = 0;
    const auto& mat = b.get_board_matrix();
    int rows = b.get_rows();
    int cols = b.get_columns();

    auto count_lines = [&](char s) {
        int two_in_line = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c <= cols - 3; ++c) {
                int cnt = (mat[r][c] == s) + (mat[r][c + 1] == s) + (mat[r][c + 2] == s);
                int empties = (mat[r][c] == '.') + (mat[r][c + 1] == '.') + (mat[r][c + 2] == '.');
                if (cnt == 2 && empties == 1) ++two_in_line;
            }
        }
        for (int c = 0; c < cols; ++c) {
            for (int r = 0; r <= rows - 3; ++r) {
                int cnt = (mat[r][c] == s) + (mat[r + 1][c] == s) + (mat[r + 2][c] == s);
                int empties = (mat[r][c] == '.') + (mat[r + 1][c] == '.') + (mat[r + 2][c] == '.');
                if (cnt == 2 && empties == 1) ++two_in_line;
            }
        }
        return two_in_line;
        };

    score += count_lines(this->symbol) * 15;
    score -= count_lines(opp_symbol) * 15;
    return score;
}

int SmartAI4x4::minimax(TicTacToe4x4& b, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_p("ai", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("opp", opp_symbol, bgf::PlayerType::AI);

    if (b.is_win(self_p) || b.is_win(opp_p) || b.is_draw(self_p) || depth >= max_depth) {
        return evaluate(b, depth);
    }

    char turn_sym = is_maximizing ? this->symbol : opp_symbol;
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return evaluate(b, depth);

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            TicTacToe4x4& mutable_b = const_cast<TicTacToe4x4&>(b);
            if (!mutable_b.update_board(m)) continue;
            int val = minimax(mutable_b, depth + 1, alpha, beta, false);
            mutable_b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            TicTacToe4x4& mutable_b = const_cast<TicTacToe4x4&>(b);
            if (!mutable_b.update_board(m)) continue;
            int val = minimax(mutable_b, depth + 1, alpha, beta, true);
            mutable_b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SmartAI4x4::choose_move() {
    const bgf::Board<char>* base_ptr = this->get_board_ptr();
    const TicTacToe4x4* game_board = dynamic_cast<const TicTacToe4x4*>(base_ptr);
    if (!game_board) return std::nullopt;

    auto moves = game_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    TicTacToe4x4 sim_board = *game_board;
    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        if (!sim_board.update_board(m)) continue;
        int score = minimax(sim_board, 1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board.undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}