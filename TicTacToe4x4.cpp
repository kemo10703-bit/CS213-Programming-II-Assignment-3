#include "TicTacToe4x4.h"

TicTacToe4x4::TicTacToe4x4() :bgf::Board<char>(4, 4, blank_symbol)
{

	n_moves = 0;
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < columns; ++c)
		{
			board[r][c] = blank_symbol;
		}
	}
	board[0][0] = 'O'; board[0][1] = 'X';board[0][2] = 'O';board[0][3] = 'X';
	board[3][0] = 'X';board[3][1] = 'O';board[3][2] = 'X';board[3][3] = 'O';
}

bool TicTacToe4x4::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	auto opt_fx = move.get_from_x();
	auto opt_fy = move.get_from_y();
	if (!opt_fx.has_value() || !opt_fy.has_value())
	{
		return false;
	}
	int fx = opt_fx.value();
	int fy = opt_fy.value();

	if (!move.has_origin())
	{
		return false;
	}
	if (!in_bounds(fx, fy) || !in_bounds(x, y))
	{
		return false;
	}
	if (board[fx][fy] != sym)
	{
		return false;
	}
	if (board[x][y] != blank_symbol)
	{
		return false;
	}
	
	int dx = (x > fx) ? (x - fx) : (fx - x);
	int dy = (y > fy) ? (y - fy) : (fy - y);
	if (dx + dy != 1)
	{
		return false;
	}

	board[x][y] = sym;
	board[fx][fy] = blank_symbol;
	++n_moves;

	return true;

}

std::vector<bgf::Move<char>> TicTacToe4x4::get_valid_moves(char symbol) const 
{
	std::vector<bgf::Move<char>>valid_moves;

	const int dx[4] = { -1,1,0,0 };
	const int dy[4] = { 0,0,-1,1 };

	for (int i = 0;i < rows;++i)
	{
		for (int j = 0;j < columns ;++j)
		{
			if (board[i][j] == symbol)
			{
				for (int dir = 0;dir < 4;++dir)
				{
					int nx = i + dx[dir];
					int ny = j + dy[dir];
					if (in_bounds(nx, ny) && board[nx][ny] == blank_symbol)
					{
						valid_moves.emplace_back(nx, ny, symbol, i, j);
					}
				}
			}
		}
	}
	return valid_moves;

}

bool TicTacToe4x4::is_win(const bgf::Player<char>& player) const
{
	char sym = player.get_symbol();


	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c <= columns - 3; ++c)
		{
			if (board[r][c] == sym && board[r][c + 1] == sym &&board[r][c + 2] == sym)
			{
				return true;
			}
		}
	}
	for (int c = 0; c < columns; ++c)
	{
		for (int r = 0; r <= rows - 3; ++r)
		{
			if (board[r][c] == sym &&
				board[r + 1][c] == sym &&
				board[r + 2][c] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0; r <= rows - 3; ++r)
	{
		for (int c = 0; c <= columns - 3; ++c)
		{
			if (board[r][c] == sym &&
				board[r + 1][c + 1] == sym &&
				board[r + 2][c + 2] == sym)
			{
				return true;
			}
		}
	}
	for (int r = 0; r <= rows - 3; ++r)
	{
		for (int c = 2; c < columns; ++c)
		{
			if (board[r][c] == sym &&
				board[r + 1][c - 1] == sym &&
				board[r + 2][c - 2] == sym)
			{
				return true;
			}
		}
	}

	return false;
}

bool TicTacToe4x4::is_draw(const bgf::Player<char>& player) const
{
	if (is_win(player))
	{
		return false;
	}
	char opp_sym = (player.get_symbol() == 'X') ? 'O' : 'X';

	bgf::Player<char>opponoent("opponent", opp_sym, bgf::PlayerType::HUMAN);
	if (is_win(opponoent))
	{
		return false;
	}

	return get_valid_moves('X').empty() && get_valid_moves('O').empty();

}

bool TicTacToe4x4::game_is_over(const bgf::Player<char>& player) const
{
	return is_win(player) || is_draw(player);
}

bool TicTacToe4x4::undo_move(const bgf::Move<char>& move)
{
	if (!move.has_origin())
	{
		return false;
	}
	int x = move.get_x();
	int y = move.get_y();
	int fx = move.get_from_x().value();
	int fy = move.get_from_y().value();
	if (!in_bounds(fx, fy) || !in_bounds(x, y) || board[x][y] != move.get_symbol() || board[fx][fy] != blank_symbol)
	{
		return false;
	}
	board[fx][fy] = move.get_symbol();
	board[x][y] = blank_symbol;
	--n_moves;
	return true;
}
