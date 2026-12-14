#include "numerical_tictoe.h"
#include "SmartAI.h"
#include <algorithm>
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {
    used.fill(false);
}

bool NumericalBoard::has_sum_15() const {
    static constexpr int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},
        {0,3,6}, {1,4,7}, {2,5,8},
        {0,4,8}, {2,4,6}
    };
    for (const auto& line : lines) {
        int a = board[line[0] / 3][line[0] % 3];
        int b = board[line[1] / 3][line[1] % 3];
        int c = board[line[2] / 3][line[2] % 3];
        if (a != BLANK && b != BLANK && c != BLANK && a + b + c == 15)
            return true;
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    const int x = move.get_x(), y = move.get_y(), number = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || number < 1 || number > 9 || used[number])
        return false;
    // The engine alternates players. The first player is odd; after each accepted move,
    // last_player records the player who made it so the next number must have opposite parity.
    if (n_moves == 0 && number % 2 == 0) return false;
    if (n_moves > 0) {
        int expected_parity = (last_player == 1) ? 0 : 1;
        if (number % 2 != expected_parity) return false;
    }

    board[x][y] = number;
    used[number] = true;
    history.emplace_back(x, y, number);
    last_player = (number % 2 == 1) ? 1 : 2;
    ++n_moves;
    winning_line = has_sum_15();
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x(), y = move.get_y(), number = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != number || number < 1 || number > 9) return false;
    if (history.empty() || history.back().get_x() != x || history.back().get_y() != y ||
        history.back().get_symbol() != number) return false;
    board[x][y] = BLANK;
    used[number] = false;
    history.pop_back();
    --n_moves;
    last_player = history.empty() ? 0 : (history.back().get_symbol() % 2 == 1 ? 1 : 2);
    winning_line = has_sum_15();
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    return winning_line && last_player == player.get_symbol();
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return n_moves == 9 && !winning_line;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_id) const {
    std::vector<bgf::Move<int>> moves;
    for (int number = (player_id == 1 ? 1 : 2); number <= 9; number += 2) {
        if (used[number]) continue;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == BLANK) moves.emplace_back(i, j, number);
    }
    return moves;
}

NumericalRandomPlayer::NumericalRandomPlayer(std::string name, int player_id)
    : bgf::Player<int>(std::move(name), player_id, bgf::PlayerType::RANDOM) {}

std::optional<bgf::Move<int>> NumericalRandomPlayer::choose_move() {
    const auto* b = this->get_board_ptr();
    if (!b) return std::nullopt;
    auto moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto make_player = [this](const std::string& label, int id) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        int choice = 1;
        std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n3. Smart AI\n> ";
        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2 or 3: ";
        }
        if (choice == 2) return std::make_shared<NumericalRandomPlayer>(name, id);
        if (choice == 3) return std::make_shared<TacticalAIPlayer<int>>(name, id);
        return std::make_shared<bgf::Player<int>>(name, id, bgf::PlayerType::HUMAN);
    };
    return { make_player("Player 1 (odd numbers)", 1), make_player("Player 2 (even numbers)", 2) };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, number;
    std::cout << "\n" << player.get_name() << " (" << (player.get_symbol() == 1 ? "odd" : "even")
              << "), enter row, column, and your number: ";
    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 ||
           number < 1 || number > 9 || number % 2 != (player.get_symbol() == 1 ? 1 : 0)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row/column 0-2 and an unused "
                  << (player.get_symbol() == 1 ? "odd" : "even") << " number: ";
    }
    return bgf::Move<int>(x, y, number);
}
