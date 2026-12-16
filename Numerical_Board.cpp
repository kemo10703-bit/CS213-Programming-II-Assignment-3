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



bool Numerical_Board::is_win(const bgf::Player<int>& player) const
{
    (void)player; 

    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0)
        {
            if (board[i][0] + board[i][1] + board[i][2] == 15)
            {
                return true;
            }
        }
    }

    for (int j = 0; j < 3; ++j)
    {
        if (board[0][j] != 0 && board[1][j] != 0 && board[2][j] != 0)
        {
            if (board[0][j] + board[1][j] + board[2][j] == 15)
            {
                return true;
            }
        }
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0)
    {
        if (board[0][0] + board[1][1] + board[2][2] == 15)
        {
            return true;
        }
    }

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0)
    {
        if (board[0][2] + board[1][1] + board[2][0] == 15)
        {
            return true;
        }
    }

    return false;
}

bool Numerical_Board::is_draw(const bgf::Player<int>& player) const
{
    return (n_moves == 9 && !is_win(player));
}
bool Numerical_Board::undo_move(const bgf::Move<int>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	int num = move.get_symbol();
	if (!in_bounds(x, y) || num < 1 || num > 9 || board[x][y] != num)
	{
		return false;
	}
	board[x][y] = 0;
	used_numbers[num] = false;
	--n_moves;
	return true;
}
