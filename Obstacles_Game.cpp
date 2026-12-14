#include "Obstacles_Game.h"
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

// Obstacles: two random obstacles after O completes each round.
ObstaclesBoard::ObstaclesBoard():bgf::Board<char>(6,6,' '){}
void ObstaclesBoard::add_obstacles(){std::vector<std::pair<int,int>>empty;for(int r=0;r<6;r++)for(int c=0;c<6;c++)if(board[r][c]==' ')empty.emplace_back(r,c);if(empty.empty())return;std::shuffle(empty.begin(),empty.end(),rng);for(int i=0;i<2&&i<(int)empty.size();i++)board[empty[i].first][empty[i].second]=BLOCK;}
bool ObstaclesBoard::has_four(char s)const{const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(int r=0;r<6;r++)for(int c=0;c<6;c++)if(board[r][c]==s)for(auto&v:d)if(line3(board,r,c,s,v[0],v[1],4))return true;return false;}
bool ObstaclesBoard::update_board(const bgf::Move<char>&m){int r=m.get_x(),c=m.get_y();char s=m.get_symbol();if(!in_bounds(r,c)||board[r][c]!=' '||(s!='X'&&s!='O'))return false;board[r][c]=s;++n_moves;if(has_four(s))winner=s;else if(s=='O')add_obstacles();return true;}
bool ObstaclesBoard::is_win(const bgf::Player<char>&p)const{return winner==p.get_symbol();}
bool ObstaclesBoard::is_draw(const bgf::Player<char>&)const{for(auto&r:board)for(char c:r)if(c==' ')return false;return winner==' ';}
std::vector<bgf::Move<char>>ObstaclesBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int r=0;r<6;r++)for(int c=0;c<6;c++)if(board[r][c]==' ')v.emplace_back(r,c,s);return v;}
std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const { return std::make_unique<ObstaclesBoard>(*this); }
ObstaclesConsoleUI::ObstaclesConsoleUI():ConsoleUI<char>(2){}
std::array<std::shared_ptr<bgf::Player<char>>,2>ObstaclesConsoleUI::setup_players(){return make_players("Player X","Player O");}
std::optional<bgf::Move<char>>ObstaclesConsoleUI::get_human_move(const bgf::Player<char>&p){return read_cell(p,6,6);}
