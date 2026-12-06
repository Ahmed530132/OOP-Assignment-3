#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_TicTacToe.h"
#include "Infinity_TicTacToe.h"
#include <iostream>
#include <limits>
#include <memory>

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

int main() {
    while (true) {
        cout << "\n====================================\n"
             << "       FCAI Board Games Menu\n"
             << "====================================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. Numerical Tic-Tac-Toe\n"
             << "3. Infinity Tic-Tac-Toe\n"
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
        default: cout << "Invalid choice. Try again.\n"; break;
        }
    }
}
