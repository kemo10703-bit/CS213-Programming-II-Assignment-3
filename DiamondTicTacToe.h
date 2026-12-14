#pragma once

#include "XO_Game.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Game #6: 5x5 grid shaped as a diamond (13 playable cells).
// A player wins with a line of 3 and a line of 4 in two different directions.
class DiamondBoard : public bgf::Board<char> {
public:
    static constexpr char EMPTY = '.';
    static constexpr char OUTSIDE = ' ';

    DiamondBoard();

    static bool is_playable(int x, int y);

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

private:
    bool has_line(char symbol, int dx, int dy, int length) const;
};

// Smart AI: depth-limited negamax with alpha-beta pruning and a heuristic.
class DiamondAIPlayer : public bgf::Player<char> {
public:
    DiamondAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    static constexpr int DEPTH = 5;
    static constexpr int WIN_SCORE = 100000;

    int evaluate(const bgf::Board<char>& board, char turn) const;
    int negamax(bgf::Board<char>& board, char turn, int depth, int alpha, int beta) const;
};

class DiamondConsoleUI : public XOConsoleUI {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
