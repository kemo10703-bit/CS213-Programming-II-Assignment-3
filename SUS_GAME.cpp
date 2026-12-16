#include "SUS_GAME.h"
#include "SmartAIFactory.h"
#include <iostream>

using namespace std;

SUSBoard::SUSBoard() : Board(3, 3, EMPTY) {
}

bool SUSBoard::check_sus(int a, int b, int c) const {
    int x1 = a / 3, y1 = a % 3;
    int x2 = b / 3, y2 = b % 3;
    int x3 = c / 3, y3 = c % 3;

    return board[x1][y1] == 'S' &&
        board[x2][y2] == 'U' &&
        board[x3][y3] == 'S';
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != EMPTY)
        return false;

    if (symbol != 'S' && symbol != 'U')
        return false;

    board[x][y] = symbol;
    n_moves++;

    int lines[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        int a = lines[i][0];
        int b = lines[i][1];
        int c = lines[i][2];

        int positions[3] = { a, b, c };
        bool contains_move = false;

        for (int j = 0; j < 3; j++) {
            if (positions[j] == x * 3 + y)
                contains_move = true;
        }

        if (contains_move && check_sus(a, b, c)) {
            if (symbol == 'S')
                s_score++;
            else
                u_score++;
        }
    }

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != symbol)
        return false;

    int lines[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        int a = lines[i][0];
        int b = lines[i][1];
        int c = lines[i][2];

        int positions[3] = { a, b, c };
        bool contains_move = false;

        for (int j = 0; j < 3; j++) {
            if (positions[j] == x * 3 + y)
                contains_move = true;
        }

        if (contains_move && check_sus(a, b, c)) {
            if (symbol == 'S')
                s_score--;
            else
                u_score--;
        }
    }

    board[x][y] = EMPTY;
    n_moves--;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && s_score == u_score;
}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S')
        return s_score;

    if (symbol == 'U')
        return u_score;

    return 0;
}

unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY)
                moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }

    return moves;
}

SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
    auto create = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        switch (prompt_player_type(label)) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return smart::sus(name, symbol);
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return { create("Player 1", 'S'), create("Player 2", 'U') };
}

optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << player.get_name() << " ("
        << player.get_symbol()
        << "), enter row and column: ";

    if (!(cin >> x >> y))
        return nullopt;

    return bgf::Move<char>(x, y, player.get_symbol());
}