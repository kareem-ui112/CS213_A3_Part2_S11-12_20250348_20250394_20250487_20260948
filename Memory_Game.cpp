#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

Memory_Game_Board::Memory_Game_Board() : XOBoard() {}

Memory_Game_UI::Memory_Game_UI() : XOConsoleUI() {}


void Memory_Game_UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            char cell = matrix[i][j];
            if (cell == 'X' || cell == 'O') {
                std::cout << std::setw(cell_width) << "#" << " |";
            } else {
                std::cout << std::setw(cell_width) << ' ' << " |";
            }
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Memory_Game_UI::setup_players() {
    auto prompt_player_type = [](const std::string& label, const std::string& name, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
                std::cout << "Choose " << label << " type:\n"
                    << "1. Human\n"
                    << "2. Random Computer\n";
                int choice = 1;
                while (!(std::cin >> choice) || choice < 1 || choice > 2) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid choice. Enter 1 or 2: ";
                }
                if (choice == 2) {
                    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                }
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            };
            return {
                prompt_player_type("Player X", prompt_player_name("Player X"), 'X'),
                prompt_player_type("Player O", prompt_player_name("Player O"), 'O')
            };
}
