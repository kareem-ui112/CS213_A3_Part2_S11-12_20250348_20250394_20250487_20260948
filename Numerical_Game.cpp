#include "Numerical_Game.h"

#include <iostream>
#include <limits>
#include <string>





// ===================== NumericalBoard =====================

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::line_is_15(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && a + b + c == 15;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int n = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) return false;  // cell invalid or taken
    if (n < 1 || n > 9 || used[n]) return false;              // bad or reused number

    bool odd_turn = (n_moves % 2 == 0);                       // Player 1 moves first
    if ((n % 2 == 1) != odd_turn) return false;               // wrong parity

    board[x][y] = n;
    used[n] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; i++) {
        if (line_is_15(board[i][0], board[i][1], board[i][2])) return true;  // row
        if (line_is_15(board[0][i], board[1][i], board[2][i])) return true;  // column
    }
    return line_is_15(board[0][0], board[1][1], board[2][2]) ||
           line_is_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int first = (symbol == 1) ? 1 : 2;  // symbol 1 = odd player, 2 = even player

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == 0)
                for (int n = first; n <= 9; n += 2)
                    if (!used[n])
                        moves.push_back(bgf::Move<int>(i, j, n));
    return moves;
}

// ===================== NumericalUI =====================

NumericalUI::NumericalUI() : bgf::ConsoleUI<int>(3) {}

std::shared_ptr<bgf::Player<int>> NumericalUI::create_player(const std::string& label, int symbol) {
    std::string name = prompt_player_name(label);

    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice;
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2)
        return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
    return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    bool odd = (player.get_symbol() == 1);
    std::cout << player.get_name() << "'s turn (" << (odd ? "odd" : "even")
              << " numbers). Enter row, column and number (e.g. 1 1 5): ";

    int x, y, n;
    if (!(std::cin >> x >> y >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(x, y, n);
}