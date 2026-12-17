//
// Created by tamerelrashied on 12/15/2026.
//
#include "Pyramid_XOgame (Game 8).h"
#include <iostream>
#include <limits>
#include<memory>

Pyramid_Board::Pyramid_Board():bgf::Board<char>(3, 5, def) {
    board[0][0]='-';
    board[0][1]='-';
    board[0][3]='-';
    board[0][4]='-';
    board[1][0]='-';
    board[1][4]='-';
    //fills the restricted cells on the board as '-' so that the player knows which ones are restricted and so that they
    //can't use them.
}

bool Pyramid_Board::update_board(const bgf::Move<char>& move) {
int x = move.get_x();
int y = move.get_y();
char sym = move.get_symbol();
    if (!in_bounds(x,y)||board[x][y] != def) {
        return false;
    }
    board[x][y] = sym;
    n_moves++;
    return true;
    //checks if the move is not within bound or if it's in an occupied cell returns false if so.
    //if not sets the cell on the board that the player picked as their symbol(X or O), adds one to the number of moves
    //and returns true
}
bool Pyramid_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    if ((board[2][0]==s&&board[2][1]==s&&board[2][2]==s)||(board[2][1]==s&&board[2][2]==s&&board[2][3]==s)||
        (board[2][2]==s&&board[2][3]==s&&board[2][4]==s)||(board[2][2]==s&&board[1][2]==s&&board[0][2]==s)||
        (board[1][1]==s&&board[1][2]==s&&board[1][3]==s)||(board[2][0]==s&&board[1][1]==s&&board[0][2]==s)||
        (board[2][4]==s&&board[1][3]==s&&board[0][2]==s)) {
        return true;
    }
    return false;
    //checks if a player has one by seeing if the current position matches any winning position.
}
bool Pyramid_Board::is_draw(const bgf::Player<char>& player) const {
    if (!is_win(player)&&n_moves==9) {
        return true;
    }
    return false;
    //checks if no player won and if the number of moves was the maximum amount returns true if so, false if not.
}
std::vector<bgf::Move<char>> Pyramid_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9-n_moves);

    for (int i = 0; i<rows;++i) {
        for (int j = 0; j<columns;++j) {
            if (board[i][j]==def) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
    //makes a vector of possible moves and returns the vector.
}
consoleUI_pyramid::consoleUI_pyramid():bgf::ConsoleUI<char>(3){}
std::array<std::shared_ptr<bgf::Player<char>>,2> consoleUI_pyramid::setup_players() {
auto create_player = [this](const std::string& name, char symbol)->std::shared_ptr<bgf::Player<char>> {
    std::string the_name = prompt_player_name(name);
    bgf::PlayerType type = prompt_player_type(name);

    switch (type) {
        case::bgf::PlayerType::AI:
            std::cout<<"no AI implemetation choosing random player \n";
            //prints that there is no AI implementation and that the player will have the type RANDOM.
        case::bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(the_name, symbol);
            //makes the player type random by creating a random player,
        case::bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(the_name, symbol, bgf::PlayerType::HUMAN);
            //makes the player type human by creating a human player.
    }
};
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
        //calls on the create_player function twice to create two players
    };
}

std::optional<bgf::Move<char>> consoleUI_pyramid::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout<<"\n"<<player.get_name()<<" ( "<<player.get_symbol()<<" ), Enter x(row) and y(column): ";
    while (!(std::cin>>x>>y) ||x<0||x>2||y<0||y>4) {
        //checks if the move is not in the bounds of the board.
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout<<"invalid move, please re enter x(0-2) and y(0-4) and make sure the cell is empty ";
        //cleans up if the move isn't the bounds of the board and tells the player that the move was invalid
        //and to re enter the values of x and y and to make sure that it is in bounds and that it is an empty cell.
    }
    return bgf::Move<char>(x,y, player.get_symbol());\
    //returns a move that the update board function will use
}
