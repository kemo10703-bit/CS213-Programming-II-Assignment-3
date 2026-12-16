#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MemoryXO_Game.h"
#include "Numerical_Board.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "SUS_GAME.h"
#include "FourInARow.h"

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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. Memory Tic-Tac-Toe\n"
                  << "3. Numerical Tic-Tac-Toe\n"
                  << "4. Misere Tic-Tac-Toe\n"
                  << "5. Diamond Tic-Tac-Toe\n"
                  << "6. SUS Game\n"
                  << "7. Four in a Row\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}
