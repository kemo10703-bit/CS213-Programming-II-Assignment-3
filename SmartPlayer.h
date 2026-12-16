#pragma once
#include "BoardGame_Framework.h"
#include <functional>
#include <random>

template <typename B, typename T>
class SmartPlayer : public bgf::Player<T> {
public:
    using Evaluator = std::function<int(const B&, T, T)>;

    SmartPlayer(std::string name, T symbol, T opponent, int depth, Evaluator evaluator = {})
        : bgf::Player<T>(std::move(name), symbol, bgf::PlayerType::AI),
          opponent(opponent), depth(depth), evaluator(std::move(evaluator)) {}

    std::optional<bgf::Move<T>> choose_move() override {
        const B* current = dynamic_cast<const B*>(this->boardPtr);
        if (!current) return std::nullopt;

        B sim = *current;
        std::vector<bgf::Move<T>> best_moves;
        int best = -INF;
        for (const auto& move : sim.get_valid_moves(this->symbol)) {
            int alpha = best == -INF ? -INF : best - 1;
            int score = score_move(sim, move, this->symbol, opponent, depth - 1, alpha, INF);
            if (score > best) {
                best = score;
                best_moves.clear();
            }
            if (score == best) best_moves.push_back(move);
        }
        if (best_moves.empty()) return std::nullopt;
        std::uniform_int_distribution<std::size_t> pick(0, best_moves.size() - 1);
        return best_moves[pick(rng)];
    }

private:
    static constexpr int INF = 100000000;
    static constexpr int WIN = 1000000;

    T opponent;
    int depth;
    Evaluator evaluator;
    std::mt19937 rng{ std::random_device{}() };

    int score_move(B& b, const bgf::Move<T>& move, T me, T other, int left, int alpha, int beta) const {
        if (!b.update_board(move)) return -INF;
        bgf::Player<T> probe("", me, bgf::PlayerType::AI);
        int score;
        if (b.is_win(probe)) score = WIN + left;
        else if (b.is_lose(probe)) score = -(WIN + left);
        else if (b.is_draw(probe)) score = 0;
        else if (left <= 0) score = evaluator ? evaluator(b, me, other) : 0;
        else {
            int reply = -INF;
            int a = -beta;
            for (const auto& next : b.get_valid_moves(other)) {
                int s = score_move(b, next, other, me, left - 1, a, -alpha);
                if (s > reply) reply = s;
                if (reply > a) a = reply;
                if (a >= -alpha) break;
            }
            score = reply == -INF ? 0 : -reply;
        }
        b.undo_move(move);
        return score;
    }
};
