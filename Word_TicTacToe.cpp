#include "Word_TicTacToe.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

struct WordCell { int row, column; };
using WordLine = array<WordCell, WordBoard::SIZE>;
const WordLine LINES[] = {
    {{{0, 0}, {0, 1}, {0, 2}}}, {{{1, 0}, {1, 1}, {1, 2}}}, {{{2, 0}, {2, 1}, {2, 2}}},
    {{{0, 0}, {1, 0}, {2, 0}}}, {{{0, 1}, {1, 1}, {2, 1}}}, {{{0, 2}, {1, 2}, {2, 2}}},
    {{{0, 0}, {1, 1}, {2, 2}}}, {{{0, 2}, {1, 1}, {2, 0}}}
};

static string read_line(const WordBoard::Grid& grid, const WordLine& line) {
    string letters;
    for (WordCell cell : line) letters += grid[cell.row][cell.column];
    return letters;
}

static char upper(char letter) {
    if (letter >= 'a' && letter <= 'z') return static_cast<char>(letter - 'a' + 'A');
    return letter;
}

static bool is_letter(char letter) {
    return letter >= 'A' && letter <= 'Z';
}

static bool is_coordinate(const string& token) {
    return token.size() == 1 && token[0] >= '0' && token[0] <= '2';
}

WordBoard::WordBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {
    ifstream file("dic.txt");
    if (!file) {
        dictionary_error = "Could not open dic.txt. Run the game from the folder containing dic.txt.";
        return;
    }
    string input;
    while (getline(file, input)) {
        istringstream line(input);
        string word, extra;
        if (!(line >> word) || word.size() != SIZE || (line >> extra)) continue;

        for (char& letter : word) letter = upper(letter);
        if (is_letter(word[0]) && is_letter(word[1]) && is_letter(word[2])) dictionary.insert(word);
    }
    if (dictionary.empty()) dictionary_error = "dic.txt contains no valid three-letter words.";
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x(), column = move.get_y();
    char letter = upper(move.get_symbol());
    if (!dictionary_error.empty() || !winning_word.empty() || !is_letter(letter) ||
        !in_bounds(row, column) || board[row][column] != BLANK) return false;
    board[row][column] = letter;
    ++n_moves;
    winning_word = find_word(board);
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    char last_player = n_moves % 2 == 1 ? '1' : '2';
    return !winning_word.empty() && player.get_symbol() == last_player;
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == SIZE * SIZE && winning_word.empty();
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    if (!dictionary_error.empty() || !winning_word.empty()) return {};

    vector<bgf::Move<char>> moves;
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            if (board[row][column] != BLANK) continue;
            for (char letter = 'A'; letter <= 'Z'; ++letter) moves.emplace_back(row, column, letter);
        }
    }
    return moves;
}

const string& WordBoard::get_dictionary_error() const { return dictionary_error; }
const string& WordBoard::get_winning_word() const { return winning_word; }

string WordBoard::find_line_word(const string& letters) const {
    if (letters.find(BLANK) != string::npos) return {};
    if (dictionary.count(letters)) return letters;
    string backward{letters[2], letters[1], letters[0]};
    if (dictionary.count(backward)) return backward;
    return {};
}

string WordBoard::find_word(const Grid& grid) const {
    for (const auto& line : LINES) {
        string word = find_line_word(read_line(grid, line));
        if (!word.empty()) return word;
    }
    return {};
}

bool WordBoard::can_win_next(const Grid& grid) const {
    for (const auto& line : LINES) {
        string letters = read_line(grid, line);
        size_t blank = letters.find(BLANK);
        if (blank == string::npos || letters.find(BLANK, blank + 1) != string::npos) continue;
        for (char letter = 'A'; letter <= 'Z'; ++letter) {
            letters[blank] = letter;
            if (!find_line_word(letters).empty()) return true;
        }
    }
    return false;
}

WordAIPlayer::WordAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const auto* game_board = dynamic_cast<const WordBoard*>(get_board_ptr());
    if (!game_board) return nullopt;

    auto moves = game_board->get_valid_moves(get_symbol());
    if (moves.empty()) return nullopt;

    const auto& grid = game_board->get_board_matrix();
    vector<bgf::Move<char>> safe_moves;
    for (const auto& move : moves) {
        auto trial = grid;
        trial[move.get_x()][move.get_y()] = move.get_symbol();
        if (!game_board->find_word(trial).empty()) return move;
        if (!game_board->can_win_next(trial)) safe_moves.push_back(move);
    }

    const auto& choices = safe_moves.empty() ? moves : safe_moves;
    uniform_int_distribution<size_t> pick(0, choices.size() - 1);
    return choices[pick(rng)];
}

shared_ptr<bgf::Player<char>> WordConsoleUI::create_player(const string& label, char symbol) {
    string name = prompt_player_name(label);
    if (!cin) throw InputClosed{};

    cout << "Choose " << label << " type\n1. Human\n2. Random Computer\n3. Smart AI\n> ";
    string input;
    while (getline(cin, input)) {
        istringstream line(input);
        char choice, extra;
        if (line >> choice && !(line >> extra)) {
            if (choice == '1') return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            if (choice == '2') return make_shared<bgf::RandomPlayer<char>>(name, symbol);
            if (choice == '3') return make_shared<WordAIPlayer>(name, symbol);
        }
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }
    throw InputClosed{};
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    cout << "\nPlace any letter. Complete a three-letter word in a row, column, or diagonal to win.\n"
         << "Words can be read in either direction.\n";
    auto first = create_player("Player 1", '1');
    auto second = create_player("Player 2", '2');
    return {first, second};
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    while (true) {
        cout << "\n" << player.get_name() << ", enter row, column (0 to 2), and a letter: ";
        string input;
        if (!getline(cin, input)) throw InputClosed{};

        istringstream line(input);
        string row, column, letter, extra;
        if (line >> row >> column >> letter && !(line >> extra) && is_coordinate(row) &&
            is_coordinate(column) && letter.size() == 1 && is_letter(upper(letter[0]))) {
            return bgf::Move<char>(row[0] - '0', column[0] - '0', letter[0]);
        }
        cout << "Invalid input. Enter row and column 0-2 and one letter A-Z.\n";
    }
}
