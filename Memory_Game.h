
#pragma once
#include "BoardGame_Framework.h" 
#include "XO_Game.h"           
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
//  Memory_Game_Board = XOBoard with no changes to the rules.
//  The board keeps the TRUE symbols ('X'/'O'), so is_win() and is_draw() still
//  work normally. Only the UI decides what the player is allowed to SEE.
// ---------------------------------------------------------------------------
class Memory_Game_Board : public XOBoard {
    public:
    Memory_Game_Board();   // just calls the XOBoard constructor (3x3 grid of blanks)
};

// ---------------------------------------------------------------------------
//  Memory_Game_UI = XOConsoleUI with a different way of PRINTING the grid.
//  The engine calls display_board_matrix(board->get_display_matrix()) after
//  every move, so overriding it here changes what appears on the screen.
// ---------------------------------------------------------------------------
class Memory_Game_UI : public XOConsoleUI {
    public:
    Memory_Game_UI();   // just calls the XOConsoleUI constructor (cell width 3)

    // "override" = replaces ConsoleUI's version, which printed 'X' and 'O' as they are.
    // Takes the matrix handed over by the engine and prints it with marks hidden.
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    // Replaces XOConsoleUI::setup_players so the menu has only 2 choices
    // (Human / Random) instead of 3 (no Smart AI for this game).
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};