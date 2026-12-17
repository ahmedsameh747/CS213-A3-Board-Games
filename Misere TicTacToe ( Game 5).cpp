#include "Misere TicTacToe ( Game 5).h"
#include <cstdlib>
#include <iostream>

// ==================== Board ====================

// 3x3 board, all cells empty
MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // the cell must be inside the board and empty
    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

// in Misere nobody wins by making a line
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

// the player loses if he makes 3 in a row
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }

    // diagonals
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;

    return false;
}

// board is full and nobody lost
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

// copy of the board, the smart player uses it to try moves
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

// all empty cells
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// ==================== Smart Player ====================

MisereSmartPlayer::MisereSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// choose a move that does not make 3 in a row
std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move() {
    std::vector<bgf::Move<char>> moves = boardPtr->get_valid_moves(symbol);
    std::vector<bgf::Move<char>> safe_moves;

    for (int i = 0; i < (int)moves.size(); i++) {
        auto copy = boardPtr->clone();
        copy->update_board(moves[i]);

        if (!copy->is_lose(*this)) {
            safe_moves.push_back(moves[i]);
        }
    }

    if (safe_moves.size() > 0) {
        return safe_moves[std::rand() % safe_moves.size()];
    }

    // no safe move, play any empty cell
    if (moves.size() > 0) {
        return moves[0];
    }
    return std::nullopt;
}

// ==================== UI ====================

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string label = "Player ";
        label += symbols[i];

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<MisereSmartPlayer>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
