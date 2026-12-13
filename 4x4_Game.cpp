// 4x4_Game.cpp
#include "4x4_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {

const int STEPS[4][2] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0} };

const int LINE_DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

const int LINE_VALUE[4] = { 0, 1, 10, 0 };

char other_symbol(char s) {
    return (s == 'X') ? 'O' : 'X';
}

} 

// ==================== 4x4_Board ====================

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    const char top[4] = { 'O', 'X', 'O', 'X' };
    const char bottom[4] = { 'X', 'O', 'X', 'O' };
    for (int c = 0; c < 4; ++c) {
        board[0][c] = top[c];
        board[3][c] = bottom[c];
    }
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_r = *move.get_from_x();
    int from_c = *move.get_from_y();
    int to_r = move.get_x();
    int to_c = move.get_y();
    char s = move.get_symbol();

    if (s == BLANK) return false;
    if (!in_bounds(from_r, from_c) || !in_bounds(to_r, to_c)) return false;
    if (board[from_r][from_c] != s) return false;          
    if (board[to_r][to_c] != BLANK) return false;         
    if (std::abs(from_r - to_r) + std::abs(from_c - to_c) != 1) return false;  

    board[from_r][from_c] = BLANK;
    board[to_r][to_c] = s;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_r = *move.get_from_x();
    int from_c = *move.get_from_y();
    int to_r = move.get_x();
    int to_c = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(from_r, from_c) || !in_bounds(to_r, to_c)) return false;
    if (board[to_r][to_c] != s || board[from_r][from_c] != BLANK) return false;

    board[to_r][to_c] = BLANK;
    board[from_r][from_c] = s;
    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != s) continue;

            for (const auto& d : LINE_DIRS) {
                int r2 = r + 2 * d[0];
                int c2 = c + 2 * d[1];
                if (in_bounds(r2, c2) &&
                    board[r + d[0]][c + d[1]] == s &&
                    board[r2][c2] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourByFourBoard::has_any_move(char symbol) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (const auto& step : STEPS) {
                int nr = r + step[0];
                int nc = c + step[1];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    if (n_moves >= MAX_MOVES) return true;
    return !has_any_move(other_symbol(player.get_symbol()));
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (const auto& step : STEPS) {
                int nr = r + step[0];
                int nc = c + step[1];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);   
                }
            }
        }
    }
    return moves;
}

// ==================== 4x4_AIPlayer ====================

FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      opponent("Opponent", other_symbol(symbol), bgf::PlayerType::HUMAN) {
}

int FourByFourAIPlayer::evaluate(const bgf::Board<char>& b) const {
    char me = symbol;
    char opp = opponent.get_symbol();
    int score = 0;

    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            for (const auto& d : LINE_DIRS) {
                int r2 = r + 2 * d[0];
                int c2 = c + 2 * d[1];
                if (!b.in_bounds(r2, c2)) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 3; ++k) {
                    char cell = b.get_cell(r + k * d[0], c + k * d[1]);
                    if (cell == me) ++mine;
                    else if (cell == opp) ++theirs;
                }
                if (theirs == 0) score += LINE_VALUE[mine];
                if (mine == 0) score -= LINE_VALUE[theirs];
            }
        }
    }
    return score;
}

int FourByFourAIPlayer::search(bgf::Board<char>& b, int depth, int alpha, int beta,
                               bool maximizing, int ply) const {
    if (b.is_win(*this)) return WIN_SCORE - ply;
    if (b.is_win(opponent)) return ply - WIN_SCORE;

    const bgf::Player<char>& just_moved = maximizing ? opponent : *this;
    if (b.is_draw(just_moved)) return 0;

    if (depth == 0) return evaluate(b);

    char side = maximizing ? symbol : opponent.get_symbol();
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(side);

    if (maximizing) {
        int best = -INF;
        for (const auto& move : moves) {
            b.update_board(move);
            best = std::max(best, search(b, depth - 1, alpha, beta, false, ply + 1));
            b.undo_move(move);
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;   
        }
        return best;
    }

    int best = INF;
    for (const auto& move : moves) {
        b.update_board(move);
        best = std::min(best, search(b, depth - 1, alpha, beta, true, ply + 1));
        b.undo_move(move);
        beta = std::min(beta, best);
        if (alpha >= beta) break;
    }
    return best;
}

std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -INF;
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves) {
        sim->update_board(move);
        int score = search(*sim, SEARCH_DEPTH - 1, -INF, INF, false, 1);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.assign(1, move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    std::uniform_int_distribution<size_t> pick(0, best_moves.size() - 1);
    return best_moves[pick(rng)];
}

// ==================== 4x4_ConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    std::cout << "\n4x4 Tic-Tac-Toe: slide one of your tokens one step up/down/left/right\n"
        << "into an empty cell. First to align three tokens wins.\n"
        << "(A draw is declared after " << FourByFourBoard::MAX_MOVES
        << " total moves or if a player cannot move.)\n\n";

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_r, from_c, to_r, to_c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter FROM row col and TO row col (0-3), e.g. 0 1 1 1: ";

    auto bad = [](int v) { return v < 0 || v > 3; };
    while (!(std::cin >> from_r >> from_c >> to_r >> to_c) ||
           bad(from_r) || bad(from_c) || bad(to_r) || bad(to_c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(to_r, to_c, player.get_symbol(), from_r, from_c);
}
