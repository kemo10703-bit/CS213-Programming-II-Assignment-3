#include "FourInARow.h"
#include "SmartAIFactory.h"
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, EMPTY) {
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int column = move.get_y();

    if (column < 0 || column >= columns) {
        return false;
    }

    for (int row = rows - 1; row >= 0; row--) {
        if (board[row][column] == EMPTY) {
            board[row][column] = move.get_symbol();
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int column = move.get_y();

    if (column < 0 || column >= columns) {
        return false;
    }

    for (int row = 0; row < rows; row++) {
        if (board[row][column] != EMPTY) {
            board[row][column] = EMPTY;
            n_moves--;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < columns; col++) {

            if (board[row][col] != symbol)
                continue;

            // Horizontal
            if (col + 3 < columns &&
                board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol &&
                board[row][col + 3] == symbol)
                return true;

            // Vertical
            if (row + 3 < rows &&
                board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol &&
                board[row + 3][col] == symbol)
                return true;

            // Diagonal down-right
            if (row + 3 < rows && col + 3 < columns &&
                board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol &&
                board[row + 3][col + 3] == symbol)
                return true;

            // Diagonal up-right
            if (row - 3 >= 0 && col + 3 < columns &&
                board[row - 1][col + 1] == symbol &&
                board[row - 2][col + 2] == symbol &&
                board[row - 3][col + 3] == symbol)
                return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player) const {

    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; col++) {
        if (board[0][col] == EMPTY) {
            moves.emplace_back(0, col, symbol);
        }
    }

    return moves;
}

FourInARowUI::FourInARowUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        char symbol = (i == 0) ? 'X' : 'O';

        std::string name;
        int choice;

        std::cout << "Enter Player " << symbol << " name: ";
        std::getline(std::cin >> std::ws, name);

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "3. Smart AI\n";
        std::cout << "Your choice: ";

        while (!(std::cin >> choice) ||
            choice < 1 || choice > 3) {

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Please enter 1, 2 or 3: ";
        }

        if (choice == 3) {
            players[i] = smart::four_in_a_row(name, symbol);
        }
        else if (choice == 2) {
            players[i] =
                std::make_shared<bgf::RandomPlayer<char>>(
                    name, symbol);
        }
        else {
            players[i] =
                std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
FourInARowUI::get_human_move(
    const bgf::Player<char>& player) {

    int column;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol()
        << "), choose a column (0 to 6): ";

    while (!(std::cin >> column) ||
        column < 0 || column > 6) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid column. Choose 0 to 6: ";
    }

    return bgf::Move<char>(
        0, column, player.get_symbol());
}