#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <optional>
#include <string>

using namespace std;
using namespace bgf;

class Board5x5 : public Board<char> {
private:
    int count_three(char sym) const;
public:
    Board5x5();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const Move<char>& move) override;
};

class UI5x5 : public ConsoleUI<char> {
public:
    UI5x5();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
