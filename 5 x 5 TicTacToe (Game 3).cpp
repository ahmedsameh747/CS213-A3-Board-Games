#include "5 x 5 TicTacToe (Game 3).h"
#include <cctype>
#include <iostream>
#include <limits>
#include <random>
#include <memory>

namespace games {
// -------------------- Game 3: 5 x 5 Tic-Tac-Toe --------------------

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5,5,' ') {}

const std::vector<std::array<std::pair<int,int>,3>>& FiveByFiveBoard::lines() {
    static const std::vector<std::array<std::pair<int,int>,3>> all = [] {
        std::vector<std::array<std::pair<int,int>,3>> v;
        const int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
        for (int r=0; r<5; ++r) {
            for (int c=0; c<5; ++c) {
                for (const auto& d : dirs) {
                    int r2=r+2*d[0], c2=c+2*d[1];
                    if (r2<0 || r2>=5 || c2<0 || c2>=5) continue;
                    v.push_back({{{r,c},{r+d[0],c+d[1]},{r2,c2}}});
                }
            }
        }
        return v;
    }();
    return all;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r=move.get_x(), c=move.get_y();
    char s=static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(r,c) || board[r][c]!=' ' || (s!='X' && s!='O') || move.has_origin())
        return false;
    board[r][c]=s;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_three_in_row(char symbol) const {
    int total=0;
    for (const auto& line : FiveByFiveBoard::lines()) {
        bool match=true;
        for (const auto& p : line)
            if (board[p.first][p.second]!=symbol) { match=false; break; }
        if (match) ++total;
    }
    return total;
}

int FiveByFiveBoard::get_score(char symbol) const { return count_three_in_row(symbol); }

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    return n_moves==24 && count_three_in_row(player.get_symbol()) >
                          count_three_in_row(player.get_symbol()=='X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    return n_moves==24 && count_three_in_row(player.get_symbol()) <
                          count_three_in_row(player.get_symbol()=='X' ? 'O' : 'X');
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves==24 && count_three_in_row('X')==count_three_in_row('O');
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r=0;r<5;++r)
        for (int c=0;c<5;++c)
            if (board[r][c]==' ') moves.emplace_back(r,c,symbol);
    return moves;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r=move.get_x(), c=move.get_y();
    if (!in_bounds(r,c) || board[r][c]!=move.get_symbol() || board[r][c]==' ') return false;
    board[r][c]=' ';
    if (n_moves>0) --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

int FiveByFiveBoard::evaluate(char perspective) const {
    char other=(perspective=='X'?'O':'X');
    return 100*(count_three_in_row(perspective)-count_three_in_row(other));
}

FiveByFiveSmartAI::FiveByFiveSmartAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name),symbol,bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    auto b=dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    auto moves=b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    // One-ply look-ahead: score every legal move, then choose the best resulting board.
    int best=-1000000;
    std::vector<bgf::Move<char>> best_moves;
    for (const auto& m : moves) {
        auto copy=std::unique_ptr<bgf::Board<char>>(b->clone());
        copy->update_board(m);
        auto after=dynamic_cast<FiveByFiveBoard*>(copy.get());
        int score=after->evaluate(this->symbol);

        // Prefer moves that create two marks in a possible three-cell segment.
        // This is a positional heuristic; final scoring still counts completed triples only.
        for (const auto& line : FiveByFiveBoard::lines()) {
            int mine=0, empty=0, theirs=0;
            for (const auto& p : line) {
                char cell=after->get_cell(p.first,p.second);
                if (cell==this->symbol) ++mine;
                else if (cell==' ') ++empty;
                else ++theirs;
            }
            if (theirs==0) score += mine*mine*2 + (empty==0 ? 0 : 1);
            else if (mine==0) score -= theirs*theirs;
        }
        if (score>best) { best=score; best_moves.clear(); best_moves.push_back(m); }
        else if (score==best) best_moves.push_back(m);
    }
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<std::size_t> pick(0,best_moves.size()-1);
    return best_moves[pick(rng)];
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>,2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>,2> p;
    for (int i=0;i<2;++i) {
        char symbol=i==0?'X':'O';
        std::string name=prompt_player_name(i==0?"Player 1 (X)":"Player 2 (O)");
        bgf::PlayerType type=prompt_player_type(i==0?"Player 1":"Player 2");
        if (type==bgf::PlayerType::RANDOM) p[i]=std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
        else if (type==bgf::PlayerType::AI) p[i]=std::make_shared<FiveByFiveSmartAI>(name,symbol);
        else p[i]=std::make_shared<bgf::Player<char>>(name,symbol,type);
    }
    return p;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r,c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-4): ";
    if (!(std::cin>>r>>c)) {
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r,c,player.get_symbol());
}

} // namespace games
