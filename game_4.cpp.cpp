#include "WordTicTacToe.h"
#include "SmartAIFactory.h"
#include <fstream>
#include <cctype>

WordBoard::WordBoard(string filename) : Board<char>(3, 3, ' ') {
    ifstream file(filename);
    string w;
    while (file >> w) {
        for (int i = 0; i < w.size(); i++) {
            w[i] = toupper(w[i]);
        }
        words.insert(w);
    }
}

bool WordBoard::check_word(char a, char b, char c) const {
    string w = "";
    w += a;
    w += b;
    w += c;
    return words.count(w) > 0;
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != ' ' || !isalpha(letter))
        return false;

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const Player<char>& player) const {
    // تشييك الصفوف والأعمدة
    for (int i = 0; i < 3; i++) {
        if (check_word(board[i][0], board[i][1], board[i][2])) return true;
        if (check_word(board[0][i], board[1][i], board[2][i])) return true;
    }

    // تشييك القطرين
    if (check_word(board[0][0], board[1][1], board[2][2])) return true;
    if (check_word(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.push_back(Move<char>(i, j, c));
                }
            }
        }
    }
    return moves;
}

WordUI::WordUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char sym[2] = { '1', '2' };

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::HUMAN)
            players[i] = make_shared<Player<char>>(name, sym[i], PlayerType::HUMAN);
        else if (type == PlayerType::AI)
            players[i] = smart::word(name, sym[i]);
        else
            players[i] = make_shared<RandomPlayer<char>>(name, sym[i]);
    }
    return players;
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player) {
    int x, y;
    char letter;
    cout << player.get_name() << ", enter row (0-2), col (0-2), and letter: ";
    if (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return Move<char>(x, y, letter);
}

bool WordBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == ' ') return false;
    board[x][y] = ' ';
    n_moves--;
    return true;
}
