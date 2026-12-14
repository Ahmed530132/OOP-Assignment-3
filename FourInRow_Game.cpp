#include "FourInRow_Game.h"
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

// Four-in-a-row
FourInRowBoard::FourInRowBoard():bgf::Board<char>(6,7,' '){}
bool FourInRowBoard::line_from(int r,int c,char s)const{const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(auto&v:d){bool ok=true;for(int k=0;k<4;k++){int x=r+k*v[0],y=c+k*v[1];if(!in_bounds(x,y)||board[x][y]!=s){ok=false;break;}}if(ok)return true;}return false;}
bool FourInRowBoard::update_board(const bgf::Move<char>&m){int c=m.get_y();char s=m.get_symbol();if(c<0||c>=7||(s!='X'&&s!='O'))return false;int r=5;while(r>=0&&board[r][c]!=' ')--r;if(r<0)return false;board[r][c]=s;++n_moves;if(line_from(r,c,s)){}return true;}
bool FourInRowBoard::is_win(const bgf::Player<char>&p)const{for(int r=0;r<6;r++)for(int c=0;c<7;c++)if(board[r][c]==p.get_symbol()&&line_from(r,c,p.get_symbol()))return true;return false;}
bool FourInRowBoard::is_draw(const bgf::Player<char>&)const{return n_moves==42;}
std::vector<bgf::Move<char>>FourInRowBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int c=0;c<7;c++)if(board[0][c]==' ')v.emplace_back(0,c,s);return v;}
std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const { return std::make_unique<FourInRowBoard>(*this); }
FourInRowConsoleUI::FourInRowConsoleUI():ConsoleUI<char>(2){}
std::array<std::shared_ptr<bgf::Player<char>>,2>FourInRowConsoleUI::setup_players(){return make_players("Player X","Player O");}
std::optional<bgf::Move<char>>FourInRowConsoleUI::get_human_move(const bgf::Player<char>&p){int c;std::cout<<p.get_name()<<" ("<<p.get_symbol()<<"), choose column (0-6): ";while(!(std::cin>>c)||c<0||c>6){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Choose column 0-6: ";}return bgf::Move<char>(0,c,p.get_symbol());}
