#pragma once

#include <optional>
#include <string>
#include "TicTacToe4x4.h"

class SmartAI4x4 : public bgf::Player<char> {
private:
    int max_depth;
    char opp_symbol;

    int evaluate(const TicTacToe4x4& b, int depth) const;
    int minimax(TicTacToe4x4& b, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    SmartAI4x4(std::string name, char symbol, int depth = 4);
    std::optional<bgf::Move<char>> choose_move() override;
};

