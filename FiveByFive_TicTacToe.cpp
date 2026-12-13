#include "FiveByFive_TicTacToe.h"
#include <cstdlib>
#include <sstream>

using namespace std;

static char other_mark(char mark) {
    return mark == 'X' ? 'O' : 'X';
}

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x(), column = move.get_y();
    char expected_mark = n_moves % 2 == 0 ? 'X' : 'O';
    if (n_moves >= MOVE_LIMIT || move.get_symbol() != expected_mark ||
        !in_bounds(row, column) || board[row][column] != BLANK) return false;
    board[row][column] = expected_mark;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_sequences(const Grid& grid, char mark) {
    // Right, down, and the two downward diagonals.
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int total = 0;

    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            if (grid[row][column] != mark) continue;

            for (const auto& direction : directions) {
                int row_step = direction[0];
                int column_step = direction[1];
                int end_row = row + 2 * row_step;
                int end_column = column + 2 * column_step;
                if (end_row >= SIZE || end_column < 0 || end_column >= SIZE) continue;

                if (grid[row + row_step][column + column_step] == mark &&
                    grid[end_row][end_column] == mark) {
                    ++total;
                }
            }
        }
    }
    return total;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    char mark = player.get_symbol();
    return n_moves == MOVE_LIMIT &&
           count_sequences(board, mark) > count_sequences(board, other_mark(mark));
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    char mark = player.get_symbol();
    return n_moves == MOVE_LIMIT &&
           count_sequences(board, mark) < count_sequences(board, other_mark(mark));
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == MOVE_LIMIT && count_sequences(board, 'X') == count_sequences(board, 'O');
}

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char mark) const {
    vector<bgf::Move<char>> moves;
    char expected_mark = n_moves % 2 == 0 ? 'X' : 'O';
    if (n_moves >= MOVE_LIMIT || mark != expected_mark) return moves;

    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            if (board[row][column] == BLANK) moves.emplace_back(row, column, mark);
        }
    }
    return moves;
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const auto* game_board = get_board_ptr();
    if (!game_board) return nullopt;

    char mark = get_symbol();
    char opponent = other_mark(mark);
    auto moves = game_board->get_valid_moves(mark);
    if (moves.empty()) return nullopt;

    const auto& grid = game_board->get_board_matrix();
    bool opponent_has_turn = game_board->get_n_moves() + 1 < FiveByFiveBoard::MOVE_LIMIT;
    int center = FiveByFiveBoard::SIZE / 2;
    auto best_move = moves.front();
    int best_score = -1;
    int best_distance = FiveByFiveBoard::SIZE;

    for (const auto& move : moves) {
        int row = move.get_x(), column = move.get_y();
        auto trial = grid;
        trial[row][column] = mark;
        int score = FiveByFiveBoard::count_sequences(trial, mark);

        if (opponent_has_turn) {
            // Any triple the opponent could make in this cell is one we can block.
            trial[row][column] = opponent;
            score += FiveByFiveBoard::count_sequences(trial, opponent);
        }

        int distance = abs(row - center) + abs(column - center);
        if (score > best_score || (score == best_score && distance < best_distance)) {
            best_score = score;
            best_distance = distance;
            best_move = move;
        }
    }
    return best_move;
}

shared_ptr<bgf::Player<char>> FiveByFiveConsoleUI::create_player(const string& label, char mark) {
    string name = prompt_player_name(label);
    if (!cin) throw InputClosed{};

    cout << "Choose " << label << " type\n1. Human\n2. Random Computer\n3. Smart AI\n> ";
    string input;
    while (getline(cin, input)) {
        istringstream line(input);
        char choice, extra;
        if (line >> choice && !(line >> extra)) {
            if (choice == '1') return make_shared<bgf::Player<char>>(name, mark, bgf::PlayerType::HUMAN);
            if (choice == '2') return make_shared<bgf::RandomPlayer<char>>(name, mark);
            if (choice == '3') return make_shared<FiveByFiveAIPlayer>(name, mark);
        }
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }
    throw InputClosed{};
}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    cout << "\nEach row, column, or diagonal of three matching marks scores one point.\n"
         << "The game ends after 24 moves. The player with the most points wins.\n";
    auto x = create_player("Player X", 'X');
    auto o = create_player("Player O", 'O');
    return {x, o};
}

static bool is_coordinate(const string& token) {
    return token.size() == 1 && token[0] >= '0' && token[0] <= '4';
}

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    while (true) {
        cout << player.get_name() << ", enter row and column (0 to 4): ";
        string input;
        if (!getline(cin, input)) throw InputClosed{};

        istringstream line(input);
        string row, column, extra;
        if (line >> row >> column && !(line >> extra) &&
            is_coordinate(row) && is_coordinate(column)) {
            return bgf::Move<char>(row[0] - '0', column[0] - '0', player.get_symbol());
        }
        cout << "Invalid input. Enter two numbers from 0 to 4.\n";
    }
}

void FiveByFiveConsoleUI::display_board_matrix(const FiveByFiveBoard::Grid& grid) const {
    bgf::ConsoleUI<char>::display_board_matrix(grid);
    cout << "X sequences: " << FiveByFiveBoard::count_sequences(grid, 'X')
         << " | O sequences: " << FiveByFiveBoard::count_sequences(grid, 'O') << "\n";
}
