#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "numerical_tictoe.h"
#include "Infinity_TicTacToe.h"
#include "Word_TicTacToe.h"
#include "FiveByFive_TicTacToe.h"
#include "Pyramid_Game.h"
#include "4x4_Game.h"
#include "Memory_Game.h"
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

using namespace std;

void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_tictactoe() {
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity_tictactoe() {
    auto ui = make_shared<InfinityConsoleUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tictactoe() {
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>();
    if (!board->get_dictionary_error().empty()) {
        ui->display_message(board->get_dictionary_error());
        return;
    }

    try {
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    } catch (const WordConsoleUI::InputClosed&) {
        ui->display_message("Input closed. Ending Word Tic-Tac-Toe.");
        return;
    }

    if (!board->get_winning_word().empty()) {
        ui->display_message("Word formed: " + board->get_winning_word());
    }
}

void play_five_by_five_tictactoe() {
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto board = make_shared<FiveByFiveBoard>();
    try {
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    } catch (const FiveByFiveConsoleUI::InputClosed&) {
        ui->display_message("Input closed. Ending 5x5 Tic-Tac-Toe.");
    }
}

void play_pyramid() {
    auto ui = make_shared<PyramidConsoleUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourByFour() {
    auto ui = make_shared<FourByFourConsoleUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n====================================\n"
             << "       FCAI Board Games Menu\n"
             << "====================================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. Numerical Tic-Tac-Toe\n"
             << "3. Infinity Tic-Tac-Toe\n"
             << "4. Word Tic-Tac-Toe\n"
             << "5. 5x5 Tic-Tac-Toe\n"
             << "6. Pyramid Tic-Tac-Toe\n"
             << "7. Memory Tic-Tac-Toe\n"
             << "8. 4x4 Tic-Tac-Toe\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 0: return 0;
        case 1: play_xo(); break;
        case 2: play_numerical_tictactoe(); break;
        case 3: play_infinity_tictactoe(); break;
        case 4:
            play_word_tictactoe();
            if (!cin) return 0;
            break;
        case 5:
            play_five_by_five_tictactoe();
            if (!cin) return 0;
            break;
        case 6: play_pyramid(); break;
        case 7: play_memory(); break;
        case 8: play_FourByFour(); break;
        default: cout << "Invalid choice. Try again.\n"; break;
        }
    }
}
