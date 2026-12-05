#include "Numerical_Board.h"
#include<vector>
Numerical_Board::Numerical_Board() : bgf::Board<int>(3,3,0)
{
	n_moves = 0;
	
	for (int i = 0;i < 10;++i)
	{
		used_numbers[i] = false;
	}

}
bool Numerical_Board::update_board(const bgf::Move<int>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	int num = move.get_symbol();

	if (!in_bounds(x, y))
	{
		return false;
	}
	if (board[x][y] != 0)
	{
		return false;
	}

	if (!is_valid_num(num))
	{
		return false;
	}

	board[x][y] = num;
	used_numbers[num] = true;
	++n_moves;
	return true;

}
std::vector<bgf::Move<int>> Numerical_Board::get_valid_moves(int symbol) const
{
	std::vector<bgf::Move<int>>valid_moves;

	if (symbol != 0)
	{
		if (symbol < 1 || symbol>9 || used_numbers[symbol])
		{
			return valid_moves;
		}
	

		bool expects_odd = is_odd();
		bool symbol_is_odd = ((symbol % 2) == 1);
		if (expects_odd != symbol_is_odd)
		{
			return valid_moves;
		}
	}
	for (int i = 0;i < rows;++i)
	{
		for (int j = 0;j < columns;++j)
		{
			if (board[i][j] == 0)
			{
				for (int num = 1;num <= 9;++num)
				{
					if (is_valid_num(num)&&(symbol==0 || num==symbol ))
					{
						valid_moves.push_back( bgf::Move<int>(i, j, num));
					}
				}
			}
		}
	}
	return valid_moves;
}


//جزئيه بتاعتك يا مالك هتكملها من هنا  بس انا هعملك فيهم شغل مبدئي ابق احذفه

//bool Numerical_Board::is_win(bgf::Player<int>* player) {
//	(void)player;
//	return false;
//}
//
//bool Numerical_Board::is_draw(bgf::Player<int>* player) {
//	(void)player;
//	return false;
//}
//
//bool Numerical_Board::game_is_over(bgf::Player<int>* player) {
//	return is_win(player) || is_draw(player);
//}