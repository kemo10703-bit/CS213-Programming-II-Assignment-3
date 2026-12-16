#pragma once

#include "BoardGame_Framework.h"
#include<vector>

class Numerical_Board :public bgf::Board<int>
{
private:
	bool used_numbers[10];

	bool is_odd()const
	{
		return (n_moves % 2) == 0;
	}

	bool is_valid_num(int num) const
	{
		if (num < 1 || num>9 || used_numbers[num])
		{
			return false;
		}
		return is_odd() ? ((num % 2) == 1) : ((num % 2) == 0);
	}
public:
	Numerical_Board();
	bool update_board(const bgf::Move<int>& move)override;
	std::vector<bgf::Move<int>>get_valid_moves(int symbol)const override;
	bool undo_move(const bgf::Move<int>& move)override;
	

	bool is_win(const bgf::Player<int>& player) const override;
	bool is_draw(const bgf::Player<int>& player) const override;

};