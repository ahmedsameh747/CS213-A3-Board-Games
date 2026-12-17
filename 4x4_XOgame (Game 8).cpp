//
// Created by tamerelrashied on 12/13/2026.
//
#include <iostream>
#include <limits>
#include "4x4_XOgame (Game 8).h"
#include <vector>
Board_4x4::Board_4x4():bgf::Board<char>(4,4,def) {
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';
    board[3][3]='O';
    board[3][2]='X';
    board[3][1]='O';
    board[3][0]='X';
    //sets the top and bottom rows of the board and makes them opposites.
}
bool Board_4x4::extradrawchecks(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    if (sym=='X'){
        for (int i = 0; i<=3;++i) {
            for (int j = 0; j<=3; j++) {
                if (board[i][j]=='O') {
                    if (in_bounds((i+1),j)&&board[i+1][j]==def||in_bounds((i),j+1)&&board[i][j+1]==def||
                        in_bounds((i-1),j)&&board[i-1][j]==def||in_bounds(i,(j-1))&&board[i][j-1]==def) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    if (sym=='O'){
        for (int i = 0; i<=3;++i) {
            for (int j = 0; j<=3; j++) {
                if (board[i][j]=='X') {
                    if (in_bounds((i+1),j)&&board[i+1][j]==def||in_bounds((i),j+1)&&board[i][j+1]==def||
                        in_bounds((i-1),j)&&board[i-1][j]==def||in_bounds(i,(j-1))&&board[i][j-1]==def) {
                        return true;
                        }
                }
            }
        }
        return false;
    }
    return false;
    //since there is a possibility that the game hasn't ended but the players symbol doesn't have a place to move to
    //this checks if there are still possible moves on the board.
}
bool Board_4x4::extraChecks(char sym, int h, int j, int k, int m) const {
    if ((sym=='X'&& board[h][j]!='X')||(sym=='O'&& board[h][j]!='O')||((k-h)>1)||((k-h)<-1)||
        ((m-j)>1)||((m-j)<-1)||(((k-h)*((k-h))==1)&&((m-j)*(m-j)==1))) {
        return true;

        }
    return false;
    //checks if the new position for the symbol is in a cell adjacent to the old one and if the player is moving their
    //own symbol.
    //returns false if they are.
}
bool Board_4x4::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    char sym = move.get_symbol();

    if (move.has_origin()) {
        int FromX = *move.get_from_x();
        int FromY = *move.get_from_y();
        // getting where to move the symbol(x,y) and the symbol itself(X,O)
        if (!in_bounds(x,y)||!in_bounds(FromX,FromY)||board[x][y]!=def||extraChecks(sym,FromX,FromY,x,y)) {
            return false;
            //checks if x and y are not on the board and if it's not empty and returns false if either is true.
        }
        board[x][y] = sym;
        board[FromX][FromY] = def;
        ++n_moves;
        return true;
    }
    else return false;
    // sets the move on the board and changes n_moves to n_moves+1 to account for the last move.
}
bool Board_4x4::is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();

for (int i =0; i<4; ++i) {
    if (board[0][i]== s && board[1][i] == s&&board[2][i] == s|| board[i][0] == s && board[i][1] == s && board[i][2] == s||
        board[1][i] == s&&board[2][i] == s && board[3][i] == s||board[i][1] == s && board[i][2]==s&& board[i][3] == s) {
        return true;
    }
}
    return (board[0][0] == s &&board[1][1] == s &&board[2][2] == s)||(board[1][1] == s &&board[2][2] == s
           &&board[3][3] == s)||(board[0][3] == s &&board[1][2] == s &&board[2][1] == s)||(board[1][2] == s &&
               board[2][1] == s &&board[3][0] == s)||(board[2][0] == s &&board[1][1] == s &&board[0][2] == s)||
                   (board[3][1] == s &&board[2][2] == s &&board[1][3] == s)||(board[3][2] == s &&
                       board[2][1] == s &&board[1][0] == s)||(board[2][3] == s &&board[1][2] == s &&board[0][1] == s);
    //checks each winning position and returns if a player won or not
}
bool Board_4x4::is_draw(const bgf::Player<char>& player) const {
return n_moves == 32&& !is_win(player)|| !is_win(player)&&!extradrawchecks(player);
    //checks if the number of moves is 32 and no player has won if so then it's a draw
    //checks if the player has no valid moves and if the player didn't win if so then it's a draw
}
std::vector<bgf::Move<char>> Board_4x4::get_valid_moves(char symbol) const {
std::vector<bgf::Move<char>> moves;
    moves.reserve(32-n_moves);
    for (int i =0; i<4; ++i) {
        for (int j = 0; j<4; ++j) {
            for (int l=0;l<4;++l) {
                for (int z=0;z<4;++z) {
                    if(!(extraChecks(symbol, i, j, l, z))&&in_bounds(i,j)&&in_bounds(l,z)&&board[l][z]==def) {
                        moves.emplace_back(l,z,symbol,i,j);
                    }
                }
            }
        }
    }
    return moves;
    //makes a vector of valid moves to pick from to the random player.
}
consoleUI_4X4::consoleUI_4X4():bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> consoleUI_4X4::setup_players() {
auto create_player = [this](const std::string& name, char symbol)->std::shared_ptr<bgf::Player<char>> {
    std::string this_name = prompt_player_name(name);
    bgf::PlayerType type = prompt_player_type(name);

    switch (type) {
        case::bgf::PlayerType::AI:
            std::cout<<"No ai implementation selecting random player\n";
        //prints that there is no AI implementation and selects random player
        case::bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(this_name, symbol);
            //makes the player type a random player by creating a random player.
        case::bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(this_name, symbol, bgf::PlayerType::HUMAN);
            //makes the player type a human player by creating a human player.
    }
};
    return{
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
        //calls on the function and creates two players.
    };
}

std::optional<bgf::Move<char>> consoleUI_4X4::get_human_move(const bgf::Player<char>& player) {
int x1,y1,x2,y2;
    std::cout<<"\n"<<player.get_name()<<"( "<<player.get_symbol()<<" ) "<<" enter x1, y1 (where the symbol is) "
                                                                  " and x2, y2(where to place it) make sure they are adjacent "
                                                                  "to each other and between 0 and 3 ";
    //prints to the player what to enter.
    while ((!(std::cin>>x1>>y1>>x2>>y2))||x1<0||x1>3||y1<0||y1>3||x2<0||x2>3||y2<0||y2>3){
        //checks if both positions(new one and old one) are within the boards boundaries.
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    std::cout<<"invalid input all numbers must be between 0 and 3: ";
        //cleans up if the inputs are invalid and prints to the player that the numbers must be between 0 and 3.
    }
    return bgf::Move<char>(x2,y2,player.get_symbol(), x1, y1);
    //returns a move for the update board function to use
}