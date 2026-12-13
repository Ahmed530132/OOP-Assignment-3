// Pyramid_Game.h

#pragma once
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <memory>
#include <optional>
#include <vector>
#include <array>
#include <random>
#include <string>

class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char OUTSIDE = '#';
    static constexpr int PLAYABLE_CELLS = 9;

    static bool is_inside(int row, int col);

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;
};


class PyramidAIPlayer : public bgf::Player<char> {
private:
    static constexpr int WIN_SCORE = 10000;
    static constexpr int INF = 1000000;

    bgf::Player<char> opponent;

    std::mt19937 rng{ std::random_device{}() };

    int search(
        bgf::Board<char>& board,
        bool maximizing,
        int alpha,
        int beta,
        int ply
    ) const;

public:
    PyramidAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class PyramidConsoleUI : public XOConsoleUI {
public:
    PyramidConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
