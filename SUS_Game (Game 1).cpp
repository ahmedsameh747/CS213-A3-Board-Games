#include "SUS_Game (Game 1).h"

#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

const int SUS_LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

SUSBoard::SUSBoard() : Board<char>(3, 3, '.') {
}

bool SUSBoard::update_board(const Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col)) return false;
    if (board[row][col] != '.') return false;
    if (symbol != 'S' && symbol != 'U') return false;

    board[row][col] = symbol;

    int square = row * 3 + col;
    int points = 0;

    for (int i = 0; i < 8; i++) {
        if (SUS_LINES[i][0] == square ||
            SUS_LINES[i][1] == square ||
            SUS_LINES[i][2] == square) {

            char first = board[SUS_LINES[i][0] / 3][SUS_LINES[i][0] % 3];
            char middle = board[SUS_LINES[i][1] / 3][SUS_LINES[i][1] % 3];
            char last = board[SUS_LINES[i][2] / 3][SUS_LINES[i][2] % 3];

            if (first == 'S' && middle == 'U' && last == 'S') {
                points++;
            }
        }
    }

    if (symbol == 'S') scoreS += points;
    else scoreU += points;

    n_moves++;
    return true;
}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S') return scoreS;
    if (symbol == 'U') return scoreU;
    return 0;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves != 9) return false;

    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) > get_score(other);
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves != 9) return false;

    char symbol = player.get_symbol();
    char other = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) < get_score(other);
}

bool SUSBoard::is_draw(const Player<char>&) const {
    return n_moves == 9 && scoreS == scoreU;
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == '.') {
                moves.push_back(Move<char>(row, col, symbol));
            }
        }
    }

    return moves;
}

SUSSmartAI::SUSSmartAI(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

optional<Move<char>> SUSSmartAI::choose_move() {
    const Board<char>* currentBoard = get_board_ptr();
    if (currentBoard == nullptr) return nullopt;

    vector<Move<char>> moves = currentBoard->get_valid_moves(get_symbol());
    if (moves.empty()) return nullopt;

    const auto& oldBoard = currentBoard->get_board_matrix();

    int bestValue = -1;
    Move<char> bestMove = moves[0];

    for (int m = 0; m < (int)moves.size(); m++) {
        auto testBoard = oldBoard;

        int row = moves[m].get_x();
        int col = moves[m].get_y();
        int square = row * 3 + col;

        testBoard[row][col] = get_symbol();

        int points = 0;

        for (int i = 0; i < 8; i++) {
            if (SUS_LINES[i][0] == square ||
                SUS_LINES[i][1] == square ||
                SUS_LINES[i][2] == square) {

                char first = testBoard[SUS_LINES[i][0] / 3][SUS_LINES[i][0] % 3];
                char middle = testBoard[SUS_LINES[i][1] / 3][SUS_LINES[i][1] % 3];
                char last = testBoard[SUS_LINES[i][2] / 3][SUS_LINES[i][2] % 3];

                if (first == 'S' && middle == 'U' && last == 'S') {
                    points++;
                }
            }
        }

        int value = points * 10;

        if (row == 1 && col == 1) value++;

        if (value > bestValue) {
            bestValue = value;
            bestMove = moves[m];
        }
    }

    return bestMove;
}

array<shared_ptr<Player<char>>, 2> SUSUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    cout << "\nPlayer 1 uses S. Player 2 uses U.\n";

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        char symbol;

        if (i == 0) symbol = 'S';
        else symbol = 'U';

        if (type == PlayerType::HUMAN) {
            players[i] = make_shared<Player<char>>(name, symbol, type);
        }
        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = make_shared<SUSSmartAI>(name, symbol);
        }
    }

    return players;
}

optional<Move<char>> SUSUI::get_human_move(const Player<char>& player) {
    int row, col;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")";
    cout << "\nEnter row and column (0-2): ";

    if (!(cin >> row >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(row, col, player.get_symbol());
}