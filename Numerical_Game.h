#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

/**
 * Numerical Tic-Tac-Toe (2 human players)
 * Player 1 uses odd numbers (1,3,5,7,9), Player 2 uses even numbers (2,4,6,8).
 * Each number can be used once. Whoever completes a line summing to 15 wins.
 * Each player can be a human or a random computer.
 *
 * Board cells: 0 = empty, otherwise the number placed.
 * Move symbol: the number being placed.
 */
class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10] = {};  // used[n] is true once number n has been placed

    bool line_is_15(int a, int b, int c) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    // Needed by bgf::RandomPlayer: all legal moves for the player with this symbol
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalUI : public bgf::ConsoleUI<int> {
private:
    std::shared_ptr<bgf::Player<int>> create_player(const std::string& label, int symbol);

public:
    NumericalUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};