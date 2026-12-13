#pragma once

#include "BoardGame_Framework.h"

class FiveByFiveBoard : public bgf::Board<char> {
public:
    static const int SIZE = 5;
    static const int MOVE_LIMIT = SIZE * SIZE - 1;
    static const char BLANK = ' ';
    using Grid = std::vector<std::vector<char>>;

    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    static int count_sequences(const Grid& grid, char mark);
};

class FiveByFiveAIPlayer : public bgf::Player<char> {
public:
    FiveByFiveAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& label, char mark);

public:
    struct InputClosed {};

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const FiveByFiveBoard::Grid& grid) const override;
};
