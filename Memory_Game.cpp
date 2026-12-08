// ============================================================================
//  Memory_Game.cpp   (COMMENTED COPY - the code is unchanged)
//  Implementation of the classes declared in Memory_Game.h.
// ============================================================================
#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <iomanip>


// Constructors: only forward to the XO base classes. All the Tic-Tac-Toe
// setup (3x3 grid, blank cells, cell width) is already done there.
Memory_Game_Board::Memory_Game_Board() : XOBoard() {}

Memory_Game_UI::Memory_Game_UI() : XOConsoleUI() {}


// Prints the grid like ConsoleUI::display_board_matrix, with ONE difference:
// a cell holding 'X' or 'O' is printed as '#' (hidden), anything else as blank.
// "matrix" is the grid given by the engine (board->get_display_matrix()).
// Because we hide marks HERE, the real board data is never modified.
void Memory_Game_UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;   // nothing to print
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    // column numbers on top (cell_width is inherited from ConsoleUI)
    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    // one printed line per row: row number, then each cell
    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            char cell = matrix[i][j];
            if (cell == 'X' || cell == 'O') {
                // occupied cell: show '#' so players know SOMETHING is there,
                // but not WHO placed it (that is the "memory" part)
                std::cout << std::setw(cell_width) << "#" << " |";
            } else {
                // empty cell: show a blank
                std::cout << std::setw(cell_width) << ' ' << " |";
            }
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
}

// Creates the two players, offering only Human or Random Computer.
// (The base ConsoleUI menu also has "Smart AI", which Memory does not support.)
std::array<std::shared_ptr<bgf::Player<char>>, 2> Memory_Game_UI::setup_players() {
    // A lambda (a small function stored in a variable) so the same code is not
    // repeated for both players. It receives the already-typed name and the
    // symbol, asks for the type, and builds the matching Player object.
    auto prompt_player_type = [](const std::string& label, const std::string& name, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
                std::cout << "Choose " << label << " type:\n"
                    << "1. Human\n"
                    << "2. Random Computer\n";
                int choice = 1;
                // Repeat while reading failed (e.g. letters) or the number is not 1 or 2.
                while (!(std::cin >> choice) || choice < 1 || choice > 2) {
                    std::cin.clear();                                                   // clear the error state
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard the bad line
                    std::cout << "Invalid choice. Enter 1 or 2: ";
                }
                if (choice == 2) {
                    // Framework's ready-made bot: picks a random move from get_valid_moves()
                    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                }
                // A plain Player of type HUMAN: the engine will ask get_human_move()
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            };
            // Player X is created first (moves first), then Player O.
            // prompt_player_name() is inherited from ConsoleUI and asks for the name.
            return {
                prompt_player_type("Player X", prompt_player_name("Player X"), 'X'),
                prompt_player_type("Player O", prompt_player_name("Player O"), 'O')
            };
}
