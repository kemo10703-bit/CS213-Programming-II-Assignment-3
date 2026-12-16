#pragma once
#include <optional>
#include <string>
#include "PyramidTicTacToe.h"

class SmartAIPyramid : public bgf::Player<char> {
private:
    int max_depth;
    char opp_symbol;

    int evaluate(const PyramidTicTacToe& b, int depth) const;
    int minimax(PyramidTicTacToe& b, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    SmartAIPyramid(std::string name, char symbol, int depth = 9);
    std::optional<bgf::Move<char>> choose_move() override;
};