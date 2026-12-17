#include "FourInARow (Game 2).h"

#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

FourBoard::FourBoard() : Board<char>(6, 7, '.') {
}

bool FourBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= 7) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    for (int row = 5; row >= 0; row--) {
        if (board[row][col] == '.') {
            board[row][col] = symbol;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourBoard::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 7; col++) {
            if (board[row][col] != symbol) continue;

            for (int d = 0; d < 4; d++) {
                int endRow = row + 3 * directions[d][0];
                int endCol = col + 3 * directions[d][1];

                if (endRow < 0 || endRow >= 6 ||
                    endCol < 0 || endCol >= 7) continue;

                if (board[row + directions[d][0]][col + directions[d][1]] == symbol &&
                    board[row + 2 * directions[d][0]][col + 2 * directions[d][1]] == symbol &&
                    board[endRow][endCol] == symbol) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourBoard::is_draw(const Player<char>&) const {
    return n_moves == 42;
}

vector<Move<char>> FourBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int col = 0; col < 7; col++) {
        if (board[0][col] == '.') {
            moves.push_back(Move<char>(0, col, symbol));
        }
    }

    return moves;
}

FourSmartAI::FourSmartAI(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

bool wouldMakeFour(const vector<vector<char>>& testBoard,
                   int row, int col, char symbol) {

    int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (int d = 0; d < 4; d++) {
        int count = 1;

        for (int side = -1; side <= 1; side += 2) {
            for (int step = 1; step <= 3; step++) {
                int r = row + side * step * directions[d][0];
                int c = col + side * step * directions[d][1];

                if (r < 0 || r >= 6 || c < 0 || c >= 7) break;
                if (testBoard[r][c] != symbol) break;

                count++;
            }
        }

        if (count >= 4) return true;
    }

    return false;
}

optional<Move<char>> FourSmartAI::choose_move() {
    const Board<char>* currentBoard = get_board_ptr();
    if (currentBoard == nullptr) return nullopt;

    const auto& board = currentBoard->get_board_matrix();

    char myMark = get_symbol();
    char otherMark = (myMark == 'X') ? 'O' : 'X';

    // First, try to win.
    for (int col = 0; col < 7; col++) {
        int row = 5;

        while (row >= 0 && board[row][col] != '.') {
            row--;
        }

        if (row >= 0) {
            auto testBoard = board;
            testBoard[row][col] = myMark;

            if (wouldMakeFour(testBoard, row, col, myMark)) {
                return Move<char>(0, col, myMark);
            }
        }
    }

    // If we cannot win, block the opponent.
    for (int col = 0; col < 7; col++) {
        int row = 5;

        while (row >= 0 && board[row][col] != '.') {
            row--;
        }

        if (row >= 0) {
            auto testBoard = board;
            testBoard[row][col] = otherMark;

            if (wouldMakeFour(testBoard, row, col, otherMark)) {
                return Move<char>(0, col, myMark);
            }
        }
    }

    // Otherwise, choose a middle column.
    int preferredColumns[7] = {3, 2, 4, 1, 5, 0, 6};

    for (int i = 0; i < 7; i++) {
        int col = preferredColumns[i];

        if (board[0][col] == '.') {
            return Move<char>(0, col, myMark);
        }
    }

    return nullopt;
}

array<shared_ptr<Player<char>>, 2> FourUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        char symbol;

        if (i == 0) symbol = 'X';
        else symbol = 'O';

        if (type == PlayerType::HUMAN) {
            players[i] = make_shared<Player<char>>(name, symbol, type);
        }
        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<FourSmartAI>(name, symbol);
        }
    }

    return players;
}

optional<Move<char>> FourUI::get_human_move(const Player<char>& player) {
    int col;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")";
    cout << "\nChoose a column (0-6): ";

    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(0, col, player.get_symbol());
}