#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <random>
#include <string>
#include <vector>

// #2 Four-in-a-row
class FourInRowBoard : public bgf::Board<char> {
    char winner=' ';
    bool line_from(int r,int c,char s) const;
public:
    FourInRowBoard();
    bool update_board(const bgf::Move<char>&) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
};
class FourInRowConsoleUI : public bgf::ConsoleUI<char> {
public: FourInRowConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&) override;
};
