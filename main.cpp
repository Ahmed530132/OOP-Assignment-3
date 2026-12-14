#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "numerical_tictoe.h"
#include "Infinity_TicTacToe.h"
#include "Word_TicTacToe.h"
#include "FiveByFive_TicTacToe.h"
#include "4x4_Game.h"
#include "Memory_Game.h"
#include "Pyramid_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "Obstacles_Game.h"
#include "Ultimate_Game.h"
#include <iostream>
#include <limits>
#include <memory>
using namespace std;

template<class T, class UI, class Board>
void run_game() {
    auto ui=make_shared<UI>(); auto board=make_shared<Board>();
    auto players=ui->setup_players(); bgf::GameEngine<T> game(board,players,ui); game.run();
}
void play_xo(){run_game<char,XOConsoleUI,XOBoard>();}
void play_numerical(){run_game<int,NumericalConsoleUI,NumericalBoard>();}
void play_infinity(){run_game<char,InfinityConsoleUI,InfinityBoard>();}
void play_five_by_five(){run_game<char,FiveByFiveConsoleUI,FiveByFiveBoard>();}
void play_four_by_four(){run_game<char,FourByFourConsoleUI,FourByFourBoard>();}
void play_memory(){run_game<char,MemoryConsoleUI,MemoryBoard>();}
void play_pyramid(){run_game<char,PyramidConsoleUI,PyramidBoard>();}
void play_four_in_row(){run_game<char,FourInRowConsoleUI,FourInRowBoard>();}
void play_misere(){run_game<char,MisereConsoleUI,MisereBoard>();}
void play_diamond(){run_game<char,DiamondConsoleUI,DiamondBoard>();}
void play_obstacles(){run_game<char,ObstaclesConsoleUI,ObstaclesBoard>();}
void play_ultimate(){run_game<char,UltimateConsoleUI,UltimateBoard>();}
void play_sus(){
    auto ui=make_shared<SUSConsoleUI>(); auto board=make_shared<SUSBoard>();
    auto players=ui->setup_players(); bgf::GameEngine<char> game(board,players,ui); game.run();
    cout<<"Final score — S: "<<board->score('S')<<" | U: "<<board->score('U')<<"\n";
}
void play_word(){
    auto ui=make_shared<WordConsoleUI>(); auto board=make_shared<WordBoard>();
    if(!board->get_dictionary_error().empty()){ui->display_message(board->get_dictionary_error());return;}
    try{auto p=ui->setup_players();bgf::GameEngine<char> game(board,p,ui);game.run();}
    catch(const WordConsoleUI::InputClosed&){ui->display_message("Input closed. Ending Word Tic-Tac-Toe.");return;}
    if(!board->get_winning_word().empty())ui->display_message("Word formed: "+board->get_winning_word());
}

int main(){
    while(true){
        cout<<"\n==================================================\n"
            <<"                 FCAI BOARD GAMES\n"
            <<"==================================================\n"
            <<" 1. SUS\n 2. Four-in-a-row\n 3. 5x5 Tic-Tac-Toe\n 4. Word Tic-Tac-Toe\n"
            <<" 5. Misere Tic-Tac-Toe\n 6. Diamond Tic-Tac-Toe\n 7. 4x4 Tic-Tac-Toe\n 8. Pyramid Tic-Tac-Toe\n"
            <<" 9. Numerical Tic-Tac-Toe\n10. Obstacles Tic-Tac-Toe\n11. Infinity Tic-Tac-Toe\n"
            <<"12. Ultimate Tic-Tac-Toe\n13. Memory Tic-Tac-Toe\n14. Classic X-O (framework example)\n 0. Exit\n"
            <<"Choose a game: ";
        int choice;
        if(!(cin>>choice)){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');cout<<"Invalid input. Enter a number.\n";continue;}
        try{
            switch(choice){
                case 0:return 0; case 1:play_sus();break; case 2:play_four_in_row();break;
                case 3:play_five_by_five();break; case 4:play_word();break;
                case 5:play_misere();break; case 6:play_diamond();break;
                case 7:play_four_by_four();break; case 8:play_pyramid();break;
                case 9:play_numerical();break; case 10:play_obstacles();break;
                case 11:play_infinity();break; case 12:play_ultimate();break;
                case 13:play_memory();break; case 14:play_xo();break;
                default:cout<<"Invalid choice. Try again.\n";
            }
        }catch(const std::exception& e){cout<<"Game error: "<<e.what()<<"\n";}
    }
}
