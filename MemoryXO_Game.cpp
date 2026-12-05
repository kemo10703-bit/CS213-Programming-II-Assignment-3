#include "MemoryXO_Game.h"

// Only the displayed copy is masked; the real board stays intact for the rules and the AI.
std::vector<std::vector<char>> MemoryXOBoard::get_display_matrix() const {
    auto view = board;
    for (auto& row : view) {
        for (char& cell : row) {
            if (cell != ' ') cell = HIDDEN;
        }
    }
    return view;
}

std::unique_ptr<bgf::Board<char>> MemoryXOBoard::clone() const {
    return std::make_unique<MemoryXOBoard>(*this);
}
