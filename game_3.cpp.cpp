#include "TicTacToe5x5.h"
#include "SmartAIFactory.h"

Board5x5::Board5x5() : Board<char>(5, 5, ' ') {}

int Board5x5::count_three(char sym) const {
    int count = 0;

    // الصفوف (أفقي)
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
                count++;
        }
    }

    // الأعمدة (رأسي)
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < 3; i++) {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym)
                count++;
        }
    }

    // القطر الرئيسي (\)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
                count++;
        }
    }

    // القطر العكسي (/)
    for (int i = 0; i < 3; i++) {
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == sym && board[i + 1][j - 1] == sym && board[i + 2][j - 2] == sym)
                count++;
        }
    }

    return count;
}

bool Board5x5::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ' || n_moves >= 24)
        return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool Board5x5::is_win(const Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return count_three(me) > count_three(other);
}

bool Board5x5::is_lose(const Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return count_three(me) < count_three(other);
}

bool Board5x5::is_draw(const Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';
    return count_three(me) == count_three(other);
}

vector<Move<char>> Board5x5::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == ' ')
                moves.push_back(Move<char>(i, j, symbol));
        }
    }
    return moves;
}

UI5x5::UI5x5() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> UI5x5::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char sym[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::HUMAN)
            players[i] = make_shared<Player<char>>(name, sym[i], PlayerType::HUMAN);
        else if (type == PlayerType::AI)
            players[i] = smart::five_by_five(name, sym[i]);
        else
            players[i] = make_shared<RandomPlayer<char>>(name, sym[i]);
    }
    return players;
}

optional<Move<char>> UI5x5::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-4): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return Move<char>(x, y, player.get_symbol());
}

bool Board5x5::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == ' ') return false;
    board[x][y] = ' ';
    n_moves--;
    return true;
}
