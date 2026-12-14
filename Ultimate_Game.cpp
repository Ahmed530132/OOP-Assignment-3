#include "Ultimate_Game.h"
#include "SmartAI.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
std::array<std::shared_ptr<bgf::Player<char>>,2> make_players(const std::string& a,const std::string& b) {
    auto make=[](const std::string& label,char s){
        std::string n; int t=1;
        std::cout<<"Enter "<<label<<" name: "; std::getline(std::cin>>std::ws,n);
        std::cout<<"Choose "<<label<<" type:\n1. Human\n2. Random Computer\n3. Smart AI\n> ";
        while(!(std::cin>>t)||t<1||t>3){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Enter 1, 2 or 3: ";}
        if(t==2)return std::shared_ptr<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(n,s));
        if(t==3)return std::shared_ptr<bgf::Player<char>>(std::make_shared<TacticalAIPlayer<char>>(n,s));
        return std::shared_ptr<bgf::Player<char>>(std::make_shared<bgf::Player<char>>(n,s,bgf::PlayerType::HUMAN));
    };
    return {make(a,'X'),make(b,'O')};
}
std::optional<bgf::Move<char>> read_cell(const bgf::Player<char>& p,int maxr,int maxc,const std::string& prompt="Enter row and column") {
    int r,c; std::cout<<"\n"<<p.get_name()<<" ("<<p.get_symbol()<<"), "<<prompt<<" (0-"<<maxr-1<<", 0-"<<maxc-1<<"): ";
    while(!(std::cin>>r>>c)||r<0||r>=maxr||c<0||c>=maxc){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Invalid coordinates. Try again: ";}
    return bgf::Move<char>(r,c,p.get_symbol());
}
bool line3(const std::vector<std::vector<char>>& b,int r,int c,char s,int dr,int dc,int n){
    for(int k=0;k<n;k++){int x=r+k*dr,y=c+k*dc;if(x<0||x>=int(b.size())||y<0||y>=int(b[0].size())||b[x][y]!=s)return false;}return true;
}
}

// Ultimate Tic-Tac-Toe
UltimateBoard::UltimateBoard():bgf::Board<char>(9,9,' '){won.fill(' ');}
bool UltimateBoard::sub_won(int b,char s)const{int br=(b/3)*3,bc=(b%3)*3;for(int r=0;r<3;r++)if(board[br+r][bc]==s&&board[br+r][bc+1]==s&&board[br+r][bc+2]==s)return true;for(int c=0;c<3;c++)if(board[br][bc+c]==s&&board[br+1][bc+c]==s&&board[br+2][bc+c]==s)return true;return(board[br][bc]==s&&board[br+1][bc+1]==s&&board[br+2][bc+2]==s)||(board[br][bc+2]==s&&board[br+1][bc+1]==s&&board[br+2][bc]==s);}
bool UltimateBoard::main_won(char s)const{for(int i=0;i<3;i++)if(won[i*3]==s&&won[i*3+1]==s&&won[i*3+2]==s)return true;for(int i=0;i<3;i++)if(won[i]==s&&won[i+3]==s&&won[i+6]==s)return true;return(won[0]==s&&won[4]==s&&won[8]==s)||(won[2]==s&&won[4]==s&&won[6]==s);}
bool UltimateBoard::update_board(const bgf::Move<char>&m){int b=m.get_x(),cell=m.get_y();char s=m.get_symbol();if(b<0||b>8||cell<0||cell>8||(s!='X'&&s!='O')||(forced!=-1&&forced!=b)||won[b]!=' ')return false;int r=(b/3)*3+cell/3,c=(b%3)*3+cell%3;if(board[r][c]!=' ')return false;board[r][c]=s;++n_moves;if(sub_won(b,s))won[b]=s;else{bool full=true;for(int rr=0;rr<3;rr++)for(int cc=0;cc<3;cc++)if(board[(b/3)*3+rr][(b%3)*3+cc]==' ')full=false;if(full)won[b]='T';}if(main_won(s))winner=s;forced=(won[cell]==' ')?cell:-1;return true;}
bool UltimateBoard::is_win(const bgf::Player<char>&p)const{return winner==p.get_symbol();}
bool UltimateBoard::is_draw(const bgf::Player<char>&)const{if(winner!=' ')return false;for(char x:won)if(x==' ')return false;return true;}
std::vector<bgf::Move<char>>UltimateBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int b=0;b<9;b++){if(forced!=-1&&b!=forced)continue;if(won[b]!=' ')continue;for(int cell=0;cell<9;cell++){int r=(b/3)*3+cell/3,c=(b%3)*3+cell%3;if(board[r][c]==' ')v.emplace_back(b,cell,s);}}return v;}
std::vector<std::vector<char>>UltimateBoard::get_display_matrix()const{auto out=board;for(int b=0;b<9;b++)if(won[b]!=' '&&won[b]!='T'){for(int r=0;r<3;r++)for(int c=0;c<3;c++)if(out[(b/3)*3+r][(b%3)*3+c]==' ')out[(b/3)*3+r][(b%3)*3+c]='.';}return out;}
std::unique_ptr<bgf::Board<char>> UltimateBoard::clone() const { return std::make_unique<UltimateBoard>(*this); }
UltimateConsoleUI::UltimateConsoleUI():ConsoleUI<char>(2){}
std::array<std::shared_ptr<bgf::Player<char>>,2>UltimateConsoleUI::setup_players(){return make_players("Player X","Player O");}
std::optional<bgf::Move<char>>UltimateConsoleUI::get_human_move(const bgf::Player<char>&p){int b,c;std::cout<<p.get_name()<<" ("<<p.get_symbol()<<"), enter small-board index and cell index (0-8 each): ";while(!(std::cin>>b>>c)||b<0||b>8||c<0||c>8){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Enter two indices from 0 to 8: ";}return bgf::Move<char>(b,c,p.get_symbol());}
