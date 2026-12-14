#include "Misere_Game.h"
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

// Misere
MisereBoard::MisereBoard():bgf::Board<char>(3,3,' '){}
bool MisereBoard::update_board(const bgf::Move<char>&m){int r=m.get_x(),c=m.get_y();char s=m.get_symbol();if(!in_bounds(r,c)||board[r][c]!=' '|| (s!='X'&&s!='O'))return false;board[r][c]=s;++n_moves;const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(auto&v:d)if(line3(board,r-2*v[0],c-2*v[1],s,v[0],v[1],3)||line3(board,r-v[0],c-v[1],s,v[0],v[1],3)||line3(board,r,c,s,v[0],v[1],3)){loser=s;break;}return true;}
bool MisereBoard::is_win(const bgf::Player<char>&)const{return false;}
bool MisereBoard::is_lose(const bgf::Player<char>&p)const{return loser==p.get_symbol();}
bool MisereBoard::is_draw(const bgf::Player<char>&)const{return n_moves==9&&loser==' ';}
std::vector<bgf::Move<char>>MisereBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int r=0;r<3;r++)for(int c=0;c<3;c++)if(board[r][c]==' ')v.emplace_back(r,c,s);return v;}
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const { return std::make_unique<MisereBoard>(*this); }
MisereConsoleUI::MisereConsoleUI():ConsoleUI<char>(3){}
std::array<std::shared_ptr<bgf::Player<char>>,2>MisereConsoleUI::setup_players(){return make_players("Player X","Player O");}
std::optional<bgf::Move<char>>MisereConsoleUI::get_human_move(const bgf::Player<char>&p){return read_cell(p,3,3);}
