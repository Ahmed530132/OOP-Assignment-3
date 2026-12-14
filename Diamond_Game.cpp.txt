#include "Diamond_Game.h"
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

// Diamond: rows have 1,3,5,3,1 playable cells (centered in 5x5).
DiamondBoard::DiamondBoard():bgf::Board<char>(5,5,' '){}
bool DiamondBoard::playable(int r,int c)const{return in_bounds(r,c);}
std::vector<std::pair<int,int>>DiamondBoard::lines(char s,int n)const{std::vector<std::pair<int,int>>out;const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(int r=0;r<5;r++)for(int c=0;c<5;c++)for(auto&v:d){bool ok=true;for(int k=0;k<n;k++){int x=r+k*v[0],y=c+k*v[1];if(!playable(x,y)||board[x][y]!=s){ok=false;break;}}if(ok)out.emplace_back(v[0],v[1]);}return out;}
bool DiamondBoard::update_board(const bgf::Move<char>&m){int r=m.get_x(),c=m.get_y();if(!playable(r,c)||board[r][c]!=' '||(m.get_symbol()!='X'&&m.get_symbol()!='O'))return false;board[r][c]=m.get_symbol();++n_moves;return true;}
bool DiamondBoard::is_win(const bgf::Player<char>&p)const{auto a=lines(p.get_symbol(),3),b=lines(p.get_symbol(),4);for(auto x:a)for(auto y:b)if(x!=y)return true;return false;}
bool DiamondBoard::is_draw(const bgf::Player<char>&)const{return n_moves>=25;}
std::vector<bgf::Move<char>>DiamondBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int r=0;r<5;r++)for(int c=0;c<5;c++)if(playable(r,c)&&board[r][c]==' ')v.emplace_back(r,c,s);return v;}
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const { return std::make_unique<DiamondBoard>(*this); }
DiamondConsoleUI::DiamondConsoleUI():ConsoleUI<char>(2){}
std::array<std::shared_ptr<bgf::Player<char>>,2>DiamondConsoleUI::setup_players(){return make_players("Player X","Player O");}
std::optional<bgf::Move<char>>DiamondConsoleUI::get_human_move(const bgf::Player<char>&p){return read_cell(p,5,5,"enter row and column on the 5x5 diamond grid");}
