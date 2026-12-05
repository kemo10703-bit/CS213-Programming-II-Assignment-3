#pragma once

#include "XO_Game.h"
#include <memory>
#include <vector>

// Memory Tic-Tac-Toe: same rules as X-O, but placed marks are hidden on screen.
class MemoryXOBoard : public XOBoard {
private:
    static constexpr char HIDDEN = '?';

public:
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};
