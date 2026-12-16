#pragma once
#include "SmartPlayer.h"
#include "Numerical_Board.h"
#include "SUS_GAME.h"
#include "FourInARow.h"
#include "TicTacToe5x5.h"
#include "WordTicTacToe.h"

namespace smart {

inline int line_score(const std::vector<std::vector<char>>& m, int length, char me, char other) {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int rows = static_cast<int>(m.size()), cols = static_cast<int>(m[0].size());
    int score = 0;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            for (auto& d : dirs) {
                int er = r + (length - 1) * d[0], ec = c + (length - 1) * d[1];
                if (er < 0 || er >= rows || ec < 0 || ec >= cols) continue;
                int mine = 0, theirs = 0;
                for (int k = 0; k < length; ++k) {
                    char v = m[r + k * d[0]][c + k * d[1]];
                    if (v == me) ++mine;
                    else if (v == other) ++theirs;
                }
                int w = mine == length || theirs == length ? 100 : 1;
                if (theirs == 0) score += w * mine * mine;
                if (mine == 0) score -= w * theirs * theirs;
            }
    return score;
}

inline std::shared_ptr<bgf::Player<int>> numerical(const std::string& name) {
    return std::make_shared<SmartPlayer<Numerical_Board, int>>(name, 0, 0, 6);
}

inline std::shared_ptr<bgf::Player<char>> sus(const std::string& name, char symbol) {
    return std::make_shared<SmartPlayer<SUSBoard, char>>(name, symbol, symbol == 'S' ? 'U' : 'S', 9,
        [](const SUSBoard& b, char me, char other) { return b.get_score(me) - b.get_score(other); });
}

inline std::shared_ptr<bgf::Player<char>> four_in_a_row(const std::string& name, char symbol) {
    return std::make_shared<SmartPlayer<FourInARowBoard, char>>(name, symbol, symbol == 'X' ? 'O' : 'X', 6,
        [](const FourInARowBoard& b, char me, char other) { return line_score(b.get_board_matrix(), 4, me, other); });
}

inline std::shared_ptr<bgf::Player<char>> five_by_five(const std::string& name, char symbol) {
    return std::make_shared<SmartPlayer<Board5x5, char>>(name, symbol, symbol == 'X' ? 'O' : 'X', 3,
        [](const Board5x5& b, char me, char other) { return line_score(b.get_board_matrix(), 3, me, other); });
}

inline std::shared_ptr<bgf::Player<char>> word(const std::string& name, char symbol) {
    return std::make_shared<SmartPlayer<WordBoard, char>>(name, symbol, symbol == '1' ? '2' : '1', 2);
}

}
