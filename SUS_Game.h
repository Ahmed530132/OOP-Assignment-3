#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <random>
#include <string>
#include <vector>

// #1 SUS: S and U are the players' fixed letters; a completed SUS line scores for the player who placed its final letter.
class SUSBoard : public bgf::Board<char> {
    int scores[2]{0,0};
    int count_lines(char letter) const;
public:
    SUSBoard();
    bool update_board(const bgf::Move<char>&) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_lose(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
    int score(char letter) const;
};
class SUSConsoleUI : public bgf::ConsoleUI<char> {
public: SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&) override;
};
