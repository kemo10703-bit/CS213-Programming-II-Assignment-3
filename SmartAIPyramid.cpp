#include "SmartAIPyramid.h"
#include <algorithm>
#include <limits>

SmartAIPyramid::SmartAIPyramid(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
    max_depth(depth),
    opp_symbol(symbol == 'X' ? 'O' : 'X') {
}

int SmartAIPyramid::evaluate(const PyramidTicTacToe& b, int depth) const {
    bgf::Player<char> self_p("ai", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("opp", opp_symbol, bgf::PlayerType::AI);

    if (b.is_win(self_p)) return 100 - depth;
    if (b.is_win(opp_p)) return -100 + depth;
    if (b.is_draw(self_p)) return 0;

    return 0;
}

int SmartAIPyramid::minimax(PyramidTicTacToe& b, int depth, int alpha, int beta, bool is_maximizing) const {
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
            if (!b.update_board(m)) continue;
            int val = minimax(b, depth + 1, alpha, beta, false);
            b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            if (!b.update_board(m)) continue;
            int val = minimax(b, depth + 1, alpha, beta, true);
            b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SmartAIPyramid::choose_move() {
    const bgf::Board<char>* base_ptr = this->get_board_ptr();
    const PyramidTicTacToe* game_board = dynamic_cast<const PyramidTicTacToe*>(base_ptr);
    if (!game_board) return std::nullopt;

    auto moves = game_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    PyramidTicTacToe sim_board = *game_board;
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