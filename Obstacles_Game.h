#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <random>
#include <string>
#include <vector>

// #10 Obstacles Tic-Tac-Toe
class ObstaclesBoard : public bgf::Board<char> {
    static constexpr char BLOCK='#';
    char winner=' ';
    std::mt19937 rng{std::random_device{}()};
    bool has_four(char s) const;
    void add_obstacles();
public:
    ObstaclesBoard();
    bool update_board(const bgf::Move<char>&) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
};
class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
public: ObstaclesConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&) override;
};
