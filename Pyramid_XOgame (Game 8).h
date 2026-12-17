//
// Created by tamerelrashied on 12/15/2026.
//

#ifndef ASSIGNMENT_3_PYRAMID_X0GAME_H
#define ASSIGNMENT_3_PYRAMID_X0GAME_H
#include "BoardGame_Framework.h"
#include<array>
#include<string>
#include<optional>
#include<vector>
class Pyramid_Board : public bgf::Board<char> {
private:
    static constexpr char def = ' ';
    //the value of empty cells.
public:
    Pyramid_Board();
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool update_board(const bgf::Move<char>& move);

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    //overriding needed functions for the board and makes a constructor.
};

class consoleUI_pyramid : public bgf::ConsoleUI<char> {
public:
    consoleUI_pyramid();

    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    //overriding needed functions for the consoleUI and makes a constructor
};
#endif //ASSIGNMENT_3_PYRAMID_X0GAME_H
