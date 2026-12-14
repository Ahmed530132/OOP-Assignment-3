#include "SUS_Game.h"
#include "SmartAI.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
std::array<std::shared_ptr<bgf::Player<char>>,2> make_players(const std::string& a,const std::string& b) {
    auto make=[](const std::string& label,char s){
        std::string n; int t=1;
        std::cout<<"Enter "<<label<<" name: "; std::getline(std::cin>>std::ws,n);
        std::cout<<"Choose "<<label<<" type:\n1. Human\n2. Random Computer\n> ";
        while(!(std::cin>>t)||t<1||t>3){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Enter 1, 2 or 3: ";}
        if(t==2)return std::shared_ptr<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(n,s));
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


class SUSSmartPlayer : public bgf::Player<char> {
public:
    SUSSmartPlayer(std::string name, char symbol) : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}
    std::optional<bgf::Move<char>> choose_move() override {
        const auto* b = dynamic_cast<const SUSBoard*>(this->get_board_ptr());
        if (!b) return std::nullopt;
        auto moves = b->get_valid_moves(this->symbol);
        if (moves.empty()) return std::nullopt;
        int best = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> selected;
        for (const auto& m : moves) {
            auto copy = std::make_unique<SUSBoard>(*b);
            if (!copy->update_board(m)) continue;
            int own = copy->score(this->symbol);
            int other = copy->score(this->symbol == 'S' ? 'U' : 'S');
            int value = (own - other) * 100 + (4 - std::abs(m.get_x()-1) - std::abs(m.get_y()-1));
            if (value > best) { best = value; selected = m; }
        }
        return selected;
    }
};

// SUS
SUSBoard::SUSBoard():bgf::Board<char>(3,3,' '){}
int SUSBoard::count_lines(char letter) const {
    const int dirs[4][2]={{0,1},{1,0},{1,1},{1,-1}}; int n=0;
    for(int r=0;r<3;r++)for(int c=0;c<3;c++)if(board[r][c]=='S')for(auto&d:dirs){int mr=r+d[0],mc=c+d[1],er=r+2*d[0],ec=c+2*d[1];if(in_bounds(er,ec)&&board[mr][mc]=='U'&&board[er][ec]=='S')n++;}
    (void)letter; return n;
}
bool SUSBoard::update_board(const bgf::Move<char>&m){int r=m.get_x(),c=m.get_y();char s=m.get_symbol();if(!in_bounds(r,c)||board[r][c]!=' '||(s!='S'&&s!='U'))return false;int before=count_lines(s);board[r][c]=s;++n_moves;int after=count_lines(s);if(after>before){scores[s=='S'?0:1]+=after-before;}return true;}
bool SUSBoard::is_win(const bgf::Player<char>&p)const{return n_moves==9&&scores[p.get_symbol()=='S'?0:1]>scores[p.get_symbol()=='S'?1:0];}
bool SUSBoard::is_lose(const bgf::Player<char>&p)const{return n_moves==9&&scores[p.get_symbol()=='S'?0:1]<scores[p.get_symbol()=='S'?1:0];}
bool SUSBoard::is_draw(const bgf::Player<char>&)const{return n_moves==9&&scores[0]==scores[1];}
std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char s)const{std::vector<bgf::Move<char>>v;for(int r=0;r<3;r++)for(int c=0;c<3;c++)if(board[r][c]==' ')v.emplace_back(r,c,s);return v;}
int SUSBoard::score(char s)const{return scores[s=='S'?0:1];}
std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const { return std::make_unique<SUSBoard>(*this); }
SUSConsoleUI::SUSConsoleUI():ConsoleUI<char>(3){}
std::array<std::shared_ptr<bgf::Player<char>>,2>SUSConsoleUI::setup_players(){auto make=[](const std::string&label,char s){std::string n;int t=1;std::cout<<"Enter "<<label<<" name: ";std::getline(std::cin>>std::ws,n);std::cout<<"Choose player type:\n1. Human\n2. Random Computer\n3. Smart AI\n> ";while(!(std::cin>>t)||t<1||t>3){std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');std::cout<<"Enter 1, 2 or 3: ";}if(t==2)return std::shared_ptr<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(n,s));if(t==3)return std::shared_ptr<bgf::Player<char>>(std::make_shared<SUSSmartPlayer>(n,s));return std::shared_ptr<bgf::Player<char>>(std::make_shared<bgf::Player<char>>(n,s,bgf::PlayerType::HUMAN));};std::cout<<"Player S always places S; Player U always places U.\n";return {make("Player S",'S'),make("Player U",'U')};}
std::optional<bgf::Move<char>>SUSConsoleUI::get_human_move(const bgf::Player<char>&p){return read_cell(p,3,3);}
