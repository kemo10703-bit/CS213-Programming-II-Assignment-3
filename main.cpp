#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MemoryXO_Game.h"
#include "Numerical_Board.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "SUS_GAME.h"
#include "FourInARow.h"
#include "TicTacToe4x4.h"
#include "PyramidTicTacToe.h"
#include "TicTacToe5x5.h"
#include "WordTicTacToe.h"

#include <iostream>
#include <memory>
#include <string>
#include <limits>

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string name;
            std::cout << "Enter Player " << (i + 1) << " name: ";
            std::getline(std::cin >> std::ws, name);
            players[i] = std::make_shared<bgf::Player<int>>(name, 0, bgf::PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override {
        int row, column, number;
        std::cout << player.get_name() << ", enter row, column, and number (1-9): ";
        if (!(std::cin >> row >> column >> number)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<int>(row, column, number);
    }
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string name;
            char symbol = (i == 0) ? 'X' : 'O';
            std::cout << "Enter Player " << symbol << " name: ";
            std::getline(std::cin >> std::ws, name);
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int fromRow, fromCol, toRow, toCol;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter FROM row/column then TO row/column (0-3): ";
        if (!(std::cin >> fromRow >> fromCol >> toRow >> toCol)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(toRow, toCol, player.get_symbol(), fromRow, fromCol);
    }
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string name;
            char symbol = (i == 0) ? 'X' : 'O';
            std::cout << "Enter Player " << symbol << " name: ";
            std::getline(std::cin >> std::ws, name);
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int row, col;
        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2; use only existing pyramid cells): ";
        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(row, col, player.get_symbol());
    }
};

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    std::cout << "Final board:";
    ui->display_board_matrix(board->get_board_matrix());
}

void play_numerical_tic_tac_toe() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical_Board>();
    auto players = ui->setup_players();
    std::cout << "\nRules: Player 1 uses odd numbers; Player 2 uses even numbers.\n"
              << "Each number 1-9 can be used once. Make a row, column, or diagonal\n"
              << "whose sum is 15. Rows and columns are indexed 0, 1, 2.\n";
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    std::cout << "\nRules: three in a row LOSES. Force your opponent to make one.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    std::cout << "\nRules: win with a line of 3 and a line of 4 in different directions.\n"
              << "They may share one mark.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<TicTacToe4x4>();
    auto players = ui->setup_players();
    std::cout << "\nMove a piece one square up, down, left, or right into an empty cell.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidTicTacToe>();
    auto players = ui->setup_players();
    std::cout << "\nEnter coordinates only for playable cells in the pyramid.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto ui = std::make_shared<UI5x5>();
    auto board = std::make_shared<Board5x5>();
    auto players = ui->setup_players();
    std::cout << "\nThe player with more three-in-a-row combinations after 24 moves wins.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tic_tac_toe() {
    auto ui = std::make_shared<WordUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
    std::cout << "\nEnter a letter with each move. A valid three-letter word wins.\n"
              << "Make sure dic.txt is available beside the executable.\n";
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n====================================\n"
                  << "        FCAI BOARD GAMES MENU\n"
                  << "====================================\n"
                  << " 1. Classic X-O (3x3)\n"
                  << " 2. Memory Tic-Tac-Toe\n"
                  << " 3. Numerical Tic-Tac-Toe\n"
                  << " 4. Misere Tic-Tac-Toe\n"
                  << " 5. Diamond Tic-Tac-Toe\n"
                  << " 6. SUS Game\n"
                  << " 7. Four in a Row\n"
                  << " 8. 4x4 Tic-Tac-Toe\n"
                  << " 9. Pyramid Tic-Tac-Toe\n"
                  << "10. 5x5 Tic-Tac-Toe\n"
                  << "11. Word Tic-Tac-Toe\n"
                  << " 0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number from 0 to 11.\n";
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: play_xo(); break;
        case 2: play_memory_xo(); break;
        case 3: play_numerical_tic_tac_toe(); break;
        case 4: play_misere(); break;
        case 5: play_diamond(); break;
        case 6: play_sus(); break;
        case 7: play_four_in_a_row(); break;
        case 8: play_4x4(); break;
        case 9: play_pyramid(); break;
        case 10: play_5x5(); break;
        case 11: play_word_tic_tac_toe(); break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    std::cout << "Thanks for playing!\n";
    return 0;
}
