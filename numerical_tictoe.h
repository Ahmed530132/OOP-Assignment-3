#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Player 1 uses odd numbers; Player 2 uses even numbers.
class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    std::array<bool, 10> used{};
    int last_player = 0; // 1 = odd-number player, 2 = even-number player
    bool winning_line = false;
    std::vector<bgf::Move<int>> history;

    bool has_sum_15() const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int player_id) const override;
};

class NumericalRandomPlayer : public bgf::Player<int> {
private:
    std::mt19937 rng{ std::random_device{}() };
public:
    NumericalRandomPlayer(std::string name, int player_id);
    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
