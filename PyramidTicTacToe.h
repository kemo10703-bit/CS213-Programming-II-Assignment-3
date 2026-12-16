#pragma once
#include "BoardGame_Framework.h"
class PyramidTicTacToe :public bgf::Board<char>
{
private:
	bool is_valid_cell(int r, int c) const;
	static constexpr char blank_symbol = '.';
public:
	PyramidTicTacToe();
	bool update_board(const bgf::Move<char>& move) override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_win(const bgf::Player<char>& player)const override;
	bool is_draw(const bgf::Player<char>& player)const override;



};

