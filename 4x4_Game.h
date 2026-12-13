// 4x4_Game.h
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <vector>

class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool has_any_move(char symbol) const;

public:
    static constexpr int MAX_MOVES = 60;

    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourAIPlayer : public bgf::Player<char> {
private:
    static constexpr int SEARCH_DEPTH = 5;      
    static constexpr int WIN_SCORE = 10000;
    static constexpr int INF = 1000000;

    bgf::Player<char> opponent;   
    std::mt19937 rng{ std::random_device{}() };

    int evaluate(const bgf::Board<char>& b) const;
    int search(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing, int ply) const;

public:
    FourByFourAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
