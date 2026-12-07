#pragma once
#include "BoardGame_Framework.h" 
#include "XO_Game.h"           
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Memory_Game_Board : public XOBoard {
    public:
    Memory_Game_Board();
};

class Memory_Game_UI : public XOConsoleUI {
    public:
    Memory_Game_UI();
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};