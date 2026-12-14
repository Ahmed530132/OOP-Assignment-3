#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <random>
#include <string>
#include <vector>

// #6 Diamond Tic-Tac-Toe
class DiamondBoard : public bgf::Board<char> {
    bool playable(int r,int c) const;
    std::vector<std::pair<int,int>> lines(char s,int length) const;
public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>&) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
};
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public: DiamondConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&) override;
};
