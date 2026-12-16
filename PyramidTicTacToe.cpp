#include "PyramidTicTacToe.h"

bool PyramidTicTacToe::is_valid_cell(int r, int c) const
{
	if (r == 0)
	{
		return c == 0;
	}
	if (r == 1)
	{ 
		return c >=0&&c<=2;
	}
	if (r == 2)
	{
		return c >= 0 && c <= 4;
	}
	return false;

}



PyramidTicTacToe::PyramidTicTacToe() :bgf::Board<char>(3,5,blank_symbol)
{
	n_moves = 0;
	for (int r = 0;r < rows;++r)
	{
		for (int c = 0;c < columns;++c)
		{
			if (is_valid_cell(r, c))
			{
				board[r][c] = blank_symbol;
			}
			else
			{
				board[r][c] = ' ';
			}
		}
	}

}

bool PyramidTicTacToe::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	if (!is_valid_cell(x, y))
	{
		return false;
	}
	if (sym != 'X' && sym != 'O')
	{
		return false;
	}
	if (board[x][y] != blank_symbol)
	{
		return false;
	}

	board[x][y] = sym;
	++n_moves;
	return true;
}

bool PyramidTicTacToe::is_win(const bgf::Player<char>& player)const
{
	char sym = player.get_symbol();
	auto line_win = [&](int r1, int c1, int r2, int c2, int r3, int c3)->bool
		{
			return board[r1][c1] == sym && board[r2][c2] == sym && board[r3][c3] == sym;
		};

	if (line_win(1, 0, 1, 1, 1, 2)) return true;
	if (line_win(2, 0, 2, 1, 2, 2)) return true;
	if (line_win(2, 1, 2, 2, 2, 3)) return true;
	if (line_win(2, 2, 2, 3, 2, 4)) return true;

	if (line_win(0, 0, 1, 1, 2, 2)) return true;

	if (line_win(0, 0, 1, 0, 2, 0)) return true;
	if (line_win(0, 0, 1, 2, 2, 4)) return true;

	return false;
}

bool PyramidTicTacToe::is_draw(const bgf::Player<char>& player)const
{
	if (is_win(player))
	{
		return false;
	}
	if (n_moves >= 9)
	{
		return true;
	}
	for (int r = 0;r < rows;++r)
	{
		for (int c = 0;c < columns;++c)
		{
			if (is_valid_cell(r, c) && board[r][c] == blank_symbol)
			{
				return false;
			}
		}
	}
	return true;
}

bool PyramidTicTacToe::undo_move(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	if (!is_valid_cell(x, y) || board[x][y] == blank_symbol)
	{
		return false;
	}
	board[x][y] = blank_symbol;
	--n_moves;
	return true;
}

std::vector<bgf::Move<char>> PyramidTicTacToe::get_valid_moves(char symbol) const
{
	std::vector<bgf::Move<char>> moves;
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < columns; ++c)
		{
			if (is_valid_cell(r, c) && board[r][c] == blank_symbol)
			{
				moves.emplace_back(r, c, symbol);
			}
		}
	}
	return moves;
}
