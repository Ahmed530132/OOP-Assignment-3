// Memory_Game.h
#pragma once
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <vector>

class MemoryBoard : public XOBoard {
public:
    static constexpr char HIDDEN = '?';

    MemoryBoard() = default;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryAIPlayer : public bgf::Player<char> {
private:
    std::array<bool, 9> mine{};          
    std::array<bool, 9> taken_by_other{}; 
    std::optional<int> last_pick;        
    int moves_at_last_pick = 0;          
    std::mt19937 rng{ std::random_device{}() };

public:
    MemoryAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class MemoryConsoleUI : public XOConsoleUI {
public:
    MemoryConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};
