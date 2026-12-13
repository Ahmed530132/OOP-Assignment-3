#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
public:
    static const int SIZE = 3;
    static const char BLANK = ' ';
    using Grid = std::vector<std::vector<char>>;

    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    const std::string& get_dictionary_error() const;
    const std::string& get_winning_word() const;

private:
    friend class WordAIPlayer;

    std::unordered_set<std::string> dictionary;
    std::string dictionary_error;
    std::string winning_word;

    std::string find_line_word(const std::string& letters) const;
    std::string find_word(const Grid& grid) const;
    bool can_win_next(const Grid& grid) const;
};

class WordAIPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    WordAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char symbol);

public:
    struct InputClosed {};

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
