// Memory_Game.cpp
#include "Memory_Game.h"
#include <iostream>

namespace {
const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

const int LINE_VALUE[3] = { 1, 3, 10 };

} 

// ==================== MemoryBoard ====================

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    bgf::Player<char> x_probe("X", 'X', bgf::PlayerType::HUMAN);
    bgf::Player<char> o_probe("O", 'O', bgf::PlayerType::HUMAN);
    if (is_win(x_probe) || is_win(o_probe) || n_moves == 9) {
        return board;
    }

    std::vector<std::vector<char>> shown = board;
    for (auto& row : shown) {
        for (char& cell : row) {
            if (cell != ' ') cell = HIDDEN;
        }
    }
    return shown;
}

// ==================== MemoryAIPlayer ====================

MemoryAIPlayer::MemoryAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> MemoryAIPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    int moves_now = board->get_n_moves();
    if (last_pick) {
        if (moves_now > moves_at_last_pick) mine[*last_pick] = true;
        else taken_by_other[*last_pick] = true;
    }

    int best_score = -1;
    std::vector<int> best_cells;
    for (int cell = 0; cell < 9; ++cell) {
        if (mine[cell] || taken_by_other[cell]) continue;

        int score = 0;
        for (const auto& line : LINES) {
            if (line[0] != cell && line[1] != cell && line[2] != cell) continue;

            int my_marks = 0;
            bool blocked = false;
            for (int idx : line) {
                if (mine[idx]) ++my_marks;
                if (taken_by_other[idx]) blocked = true;
            }
            if (!blocked) score += LINE_VALUE[my_marks];
        }

        if (score > best_score) {
            best_score = score;
            best_cells.assign(1, cell);
        }
        else if (score == best_score) {
            best_cells.push_back(cell);
        }
    }

    if (best_cells.empty()) return std::nullopt;

    std::uniform_int_distribution<size_t> pick(0, best_cells.size() - 1);
    int chosen = best_cells[pick(rng)];

    last_pick = chosen;
    moves_at_last_pick = moves_now;
    return bgf::Move<char>(chosen / 3, chosen % 3, symbol);
}

// ==================== MemoryConsoleUI ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MemoryAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    std::cout << "\nMemory Tic-Tac-Toe: every mark is hidden as '" << MemoryBoard::HIDDEN
        << "' as soon as it is placed.\n"
        << "Remember where everyone played. Choosing a taken cell is rejected.\n\n";

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

