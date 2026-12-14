#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <random>
#include <string>
#include <vector>

// #12 Ultimate Tic-Tac-Toe. Move coordinates: x = small-board index, y = cell index.
class UltimateBoard : public bgf::Board<char> {
    std::array<char,9> won{};
    int forced=-1;
    char winner=' ';
    bool sub_won(int b,char s) const;
    bool main_won(char s) const;
public:
    UltimateBoard();
    bool update_board(const bgf::Move<char>&) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};
class UltimateConsoleUI : public bgf::ConsoleUI<char> {
public: UltimateConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&) override;
};
