// Pyramid_Game.cpp

#include "Pyramid_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <utility>

namespace {

const int WIN_LINES[7][3][2] = {
    { {2, 0}, {2, 1}, {2, 2} },
    { {2, 1}, {2, 2}, {2, 3} },
    { {2, 2}, {2, 3}, {2, 4} },
    { {1, 1}, {1, 2}, {1, 3} },
    { {0, 2}, {1, 2}, {2, 2} },
    { {0, 2}, {1, 1}, {2, 0} },
    { {0, 2}, {1, 3}, {2, 4} }
};
}
// ==================== PyramidBoard ====================

bool PyramidBoard::is_inside(int row, int col) {
    return col >= 2 - row && col <= 2 + row;
}


PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {

            if (!is_inside(r, c)) {
                board[r][c] = OUTSIDE;
            }
        }
    }
}


bool PyramidBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();

    ++n_moves;

    return true;
}


bool PyramidBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) ||
        board[x][y] == BLANK ||
        board[x][y] == OUTSIDE) {
        return false;
    }

    board[x][y] = BLANK;

    --n_moves;

    return true;
}


bool PyramidBoard::is_win(const bgf::Player<char>& player) const {

    char s = player.get_symbol();

    for (const auto& line : WIN_LINES) {

        if (board[line[0][0]][line[0][1]] == s &&
            board[line[1][0]][line[1][1]] == s &&
            board[line[2][0]][line[2][1]] == s) {

            return true;
        }
    }

    return false;
}


bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == PLAYABLE_CELLS && !is_win(player);
}


std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {

    return std::make_unique<PyramidBoard>(*this);
}


std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    moves.reserve(PLAYABLE_CELLS - n_moves);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {

            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}


// ==================== Pyramid_AIPlayer ====================

PyramidAIPlayer::PyramidAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI
    ),
    opponent(
        "Opponent",
        symbol == 'X' ? 'O' : 'X',
        bgf::PlayerType::HUMAN
    ) {
}


int PyramidAIPlayer::search(
    bgf::Board<char>& b,
    bool maximizing,
    int alpha,
    int beta,
    int ply
) const {
    if (b.is_win(*this)) {
        return WIN_SCORE - ply;
    }

    if (b.is_win(opponent)) {
        return ply - WIN_SCORE;
    }
    if (b.get_n_moves() >= 9) {
        return 0;
    }

    char side = maximizing
        ? symbol
        : opponent.get_symbol();

    std::vector<bgf::Move<char>> moves =
        b.get_valid_moves(side);

    if (moves.empty()) {
        return 0;
    }
    if (maximizing) {

        int best = -INF;

        for (const auto& move : moves) {

            if (!b.update_board(move)) {
                continue;
            }

            int score = search(
                b,
                false,
                alpha,
                beta,
                ply + 1
            );

            b.undo_move(move);

            best = std::max(best, score);

            alpha = std::max(alpha, best);

            if (alpha >= beta) {
                break;
            }
        }

        return best;
    }
    int best = INF;

    for (const auto& move : moves) {

        if (!b.update_board(move)) {
            continue;
        }

        int score = search(
            b,
            true,
            alpha,
            beta,
            ply + 1
        );

        b.undo_move(move);

        best = std::min(best, score);

        beta = std::min(beta, best);

        if (alpha >= beta) {
            break;
        }
    }
    return best;
}


std::optional<bgf::Move<char>>
PyramidAIPlayer::choose_move() {

    const bgf::Board<char>* board = get_board_ptr();

    if (!board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> simulation =
        board->clone();

    if (!simulation) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves =
        simulation->get_valid_moves(symbol);

    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = -INF;

    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves) {

        if (!simulation->update_board(move)) {
            continue;
        }
        int score = search(
            *simulation,
            false,
            -INF,
            INF,
            1
        );
        simulation->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }
    if (best_moves.empty()) {
        return std::nullopt;
    }
    std::uniform_int_distribution<std::size_t> pick(
        0,
        best_moves.size() - 1
    );
    return best_moves[pick(rng)];
}

// ==================== PyramidConsoleUI ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

        case bgf::PlayerType::RANDOM:

            return std::make_shared<bgf::RandomPlayer<char>>(
                name,
                symbol
            );

        case bgf::PlayerType::AI:

            return std::make_shared<PyramidAIPlayer>(
                name,
                symbol
            );

        case bgf::PlayerType::HUMAN:
        default:

            return std::make_shared<bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN
            );
        }
    };

    std::cout
        << "\nPyramid Tic-Tac-Toe\n"
        << "First to align three marks wins.\n\n";

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


// ==================== Human Input ====================

std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, col;

    std::cout
        << "\n"
        << player.get_name()
        << " (" << player.get_symbol()
        << "), enter row (0-2) and column (0-4): ";

    while (
        !(std::cin >> row >> col) ||
        row < 0 || row > 2 ||
        col < 0 || col > 4
    ) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout
            << "Invalid input. Enter row 0-2 and column 0-4: ";
    }

    return bgf::Move<char>(
        row,
        col,
        player.get_symbol()
    );
}
