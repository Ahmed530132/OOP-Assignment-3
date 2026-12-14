#include "Infinity_TicTacToe.h"
#include "SmartAI.h"
#include <iostream>
#include <limits>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::has_line(char symbol) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) return true;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) return true;
    }
    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || (symbol != 'X' && symbol != 'O')) return false;

    board[x][y] = symbol;
    move_order.push_back({x, y, symbol});
    ++n_moves;

    // Check the newly completed line before the oldest mark is removed.
    if (has_line(symbol)) {
        winner = symbol;
        return true;
    }

    // Starting with move 7, remove the oldest mark after every non-winning turn.
    if (move_order.size() > 6) {
        const PlacedMark oldest = move_order.front();
        move_order.pop_front();
        board[oldest.row][oldest.col] = BLANK;
        --n_moves;
    }
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    if (move_order.empty()) return false;
    const PlacedMark latest = move_order.back();
    if (latest.row != move.get_x() || latest.col != move.get_y() || latest.symbol != move.get_symbol())
        return false;
    move_order.pop_back();
    board[latest.row][latest.col] = BLANK;
    --n_moves;
    winner = BLANK;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return winner == player.get_symbol();
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false; // The board keeps cycling; the game ends when someone forms a line.
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto make_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        int choice = 1;
        std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n3. Smart AI\n> ";
        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2 or 3: ";
        }
        if (choice == 2) return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (choice == 3) return std::make_shared<TacticalAIPlayer<char>>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return { make_player("Player X", 'X'), make_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
