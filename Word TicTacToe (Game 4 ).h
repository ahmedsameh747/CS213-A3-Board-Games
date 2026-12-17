#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <string>
#include <unordered_set>
#include <vector>

namespace games {
class WordBoard : public bgf::Board<char> {
private:
    std::unordered_set<std::string> dictionary;
    bool last_move_won = false;
    std::pair<int,int> last_position{-1,-1};
    static const std::vector<std::array<std::pair<int,int>,3>>& lines();
    bool is_dictionary_word(const std::array<char,3>& letters) const;
    bool line_can_form_word(const std::array<char,3>& letters) const;
    void load_dictionary(const std::string& filename);
public:
    explicit WordBoard(const std::string& dictionary_file = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool is_valid_word(const std::string& word) const;
    int potential_score() const;
    int get_potential_for_move(const bgf::Move<char>& move) const;
};
class WordSmartAI : public bgf::Player<char> {
public:
    WordSmartAI(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
} 
