#pragma once
#include "BoardGame_Framework.h"

class ObstaclesBoard : public bgf::Board<char>
{
public:
    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

private:
    bool check_four(char symbol) const;
    void add_obstacles();
};

class ObstaclesUI : public bgf::ConsoleUI<char>
{
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};