#include "Word TicTacToe (Game 4 ).h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <memory>

namespace games {
// -------------------- Game 4: Word Tic-Tac-Toe --------------------

WordBoard::WordBoard(const std::string& dictionary_file) : bgf::Board<char>(3,3,' ') {
    load_dictionary(dictionary_file);
}

const std::vector<std::array<std::pair<int,int>,3>>& WordBoard::lines() {
    static const std::vector<std::array<std::pair<int,int>,3>> all = {
        {{{0,0},{0,1},{0,2}}}, {{{1,0},{1,1},{1,2}}}, {{{2,0},{2,1},{2,2}}},
        {{{0,0},{1,0},{2,0}}}, {{{0,1},{1,1},{2,1}}}, {{{0,2},{1,2},{2,2}}},
        {{{0,0},{1,1},{2,2}}}, {{{0,2},{1,1},{2,0}}}
    };
    return all;
}

void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;
    while (file >> word) {
        if (word.size()!=3) continue;
        for (char& ch : word) ch=static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        dictionary.insert(word);
    }
}

bool WordBoard::is_valid_word(const std::string& word) const {
    return dictionary.find(word)!=dictionary.end();
}

bool WordBoard::is_dictionary_word(const std::array<char,3>& letters) const {
    std::string word(letters.begin(),letters.end());
    return is_valid_word(word);
}

bool WordBoard::line_can_form_word(const std::array<char,3>& letters) const {
    for (const std::string& word : dictionary) {
        bool fits=true;
        for (int i=0;i<3;++i)
            if (letters[i]!=' ' && letters[i]!=word[i]) { fits=false; break; }
        if (fits) return true;
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r=move.get_x(), c=move.get_y();
    char letter=static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(r,c) || board[r][c]!=' ' || letter<'A' || letter>'Z' || move.has_origin())
        return false;
    board[r][c]=letter;
    ++n_moves;
    last_position={r,c};
    last_move_won=false;

    for (const auto& line : WordBoard::lines()) {
        bool contains=false;
        std::array<char,3> letters{};
        for (int i=0;i<3;++i) {
            letters[i]=board[line[i].first][line[i].second];
            if (line[i].first==r && line[i].second==c) contains=true;
        }
        if (contains && is_dictionary_word(letters)) {
            last_move_won=true;
            break;
        }
    }
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const { return last_move_won; }
bool WordBoard::is_draw(const bgf::Player<char>&) const { return n_moves==9 && !last_move_won; }

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int r=0;r<3;++r)
        for (int c=0;c<3;++c)
            if (board[r][c]==' ')
                for (char letter='A';letter<='Z';++letter)
                    moves.emplace_back(r,c,letter);
    return moves;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r=move.get_x(), c=move.get_y();
    if (!in_bounds(r,c) || board[r][c]!=move.get_symbol() || board[r][c]==' ') return false;
    board[r][c]=' ';
    if (n_moves>0) --n_moves;
    last_move_won=false;
    last_position={-1,-1};
    return true;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

int WordBoard::potential_score() const {
    int score=0;
    for (const auto& line : WordBoard::lines()) {
        std::array<char,3> letters{};
        int filled=0;
        for (int i=0;i<3;++i) {
            letters[i]=board[line[i].first][line[i].second];
            if (letters[i]!=' ') ++filled;
        }
        if (filled>0 && line_can_form_word(letters))
            score += (filled==2 ? 20 : filled==1 ? 4 : 0);
    }
    return score;
}

int WordBoard::get_potential_for_move(const bgf::Move<char>& move) const {
    auto copy=std::make_unique<WordBoard>(*this);
    if (!copy->update_board(move)) return -100000;
    if (copy->last_move_won) return 100000;
    return copy->potential_score();
}

WordSmartAI::WordSmartAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name),symbol,bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> WordSmartAI::choose_move() {
    auto b=dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    auto moves=b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best=-1000000;
    std::vector<bgf::Move<char>> best_moves;
    for (const auto& m : moves) {
        int score=b->get_potential_for_move(m);
        // Favor central cells because they belong to more possible word lines.
        if (m.get_x()==1 && m.get_y()==1) score+=2;
        if (score>best) { best=score; best_moves.clear(); best_moves.push_back(m); }
        else if (score==best) best_moves.push_back(m);
    }
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<std::size_t> pick(0,best_moves.size()-1);
    return best_moves[pick(rng)];
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>,2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>,2> p;
    const char symbols[2]={'X','O'};
    for (int i=0;i<2;++i) {
        std::string name=prompt_player_name(i==0?"Player 1":"Player 2");
        bgf::PlayerType type=prompt_player_type(i==0?"Player 1":"Player 2");
        if (type==bgf::PlayerType::RANDOM) p[i]=std::make_shared<bgf::RandomPlayer<char>>(name,symbols[i]);
        else if (type==bgf::PlayerType::AI) p[i]=std::make_shared<WordSmartAI>(name,symbols[i]);
        else p[i]=std::make_shared<bgf::Player<char>>(name,symbols[i],type);
    }
    return p;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r,c;
    char letter;
    std::cout << player.get_name() << ", enter row, column (0-2), and letter: ";
    if (!(std::cin>>r>>c>>letter)) {
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        return std::nullopt;
    }
    letter=static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(r,c,letter);
}

} 
