#include "ObstaclesGame (Game 10).h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace bgf;

ObstaclesBoard::ObstaclesBoard() : Board<char>(6, 6, '.')
{
    srand(time(0));
}

bool ObstaclesBoard::update_board(const Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != '.')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;

    
    if (check_four(symbol))
        return true;

    
    if (n_moves % 2 == 0)
        add_obstacles();

    return true;
}

void ObstaclesBoard::add_obstacles()
{
    int added = 0;

    while (added < 2)
    {
        int row = rand() % 6;
        int col = rand() % 6;

        if (board[row][col] == '.')
        {
            board[row][col] = '#';
            added++;
        }

        
        bool emptyFound = false;

        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                if (board[r][c] == '.')
                    emptyFound = true;
            }
        }

        if (!emptyFound)
            break;
    }
}

bool ObstaclesBoard::check_four(char symbol) const
{
    // Horizontal.
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c <= 2; c++)
        {
            if (board[r][c] == symbol &&
                board[r][c+1] == symbol &&
                board[r][c+2] == symbol &&
                board[r][c+3] == symbol)
                return true;
        }
    }

    // Vertical.
    for (int r = 0; r <= 2; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            if (board[r][c] == symbol &&
                board[r+1][c] == symbol &&
                board[r+2][c] == symbol &&
                board[r+3][c] == symbol)
                return true;
        }
    }

    // Diagonal down-right.
    for (int r = 0; r <= 2; r++)
    {
        for (int c = 0; c <= 2; c++)
        {
            if (board[r][c] == symbol &&
                board[r+1][c+1] == symbol &&
                board[r+2][c+2] == symbol &&
                board[r+3][c+3] == symbol)
                return true;
        }
    }

    // Diagonal down-left.
    for (int r = 0; r <= 2; r++)
    {
        for (int c = 3; c < 6; c++)
        {
            if (board[r][c] == symbol &&
                board[r+1][c-1] == symbol &&
                board[r+2][c-2] == symbol &&
                board[r+3][c-3] == symbol)
                return true;
        }
    }

    return false;
}

bool ObstaclesBoard::is_win(const Player<char>& player) const
{
    return check_four(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const Player<char>& player) const
{
    for (int r = 0; r < 6; r++)
    {
        for (int c = 0; c < 6; c++)
        {
            if (board[r][c] == '.')
                return false;
        }
    }

    return true;
}

array<shared_ptr<Player<char>>, 2> ObstaclesUI::setup_players()
{
    string name1, name2;

    cout << "Enter Player 1 name: ";
    cin >> name1;

    cout << "Enter Player 2 name: ";
    cin >> name2;

    return
    {
        make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN),
        make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN)
    };
}

optional<Move<char>> ObstaclesUI::get_human_move(const Player<char>& player)
{
    int row, col;

    cout << player.get_name() << " (" << player.get_symbol() << ")\n";
    cout << "Enter row (0-5): ";
    cin >> row;

    cout << "Enter column (0-5): ";
    cin >> col;

    return Move<char>(row, col, player.get_symbol());
}