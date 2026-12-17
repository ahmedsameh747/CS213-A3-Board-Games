//
// Created by tamerelrashied on 12/13/2026.
//

#ifndef ASSIGNMENT_3_4X4_XOGAME_H
#define ASSIGNMENT_3_4X4_XOGAME_H
#include "BoardGame_Framework.h"
#include <array>
#include <string>
#include <vector>
#include <optional>
class Board_4x4 : public bgf::Board<char>{
    //making a 4x4 board by inheriting from the board class in the framework

private:
    static constexpr char def = ' ';
public:
    Board_4x4();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool extraChecks(char sym, int h, int j, int k, int m) const ;
    bool extradrawchecks(const bgf::Player<char>& player) const;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    //overriding some needed functions for the board and adding two functions for extra checks
};
class consoleUI_4X4 : public bgf::ConsoleUI<char> {
public:
    consoleUI_4X4();

    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    //overriding needed functions for the consoleUI.
};
//overriding these functions to define them in the cpp file later and implement the 4x4 XO games logic using the
//XO game header file as a reference

#endif //ASSIGNMENT_3_4X4_XOGAME_H
