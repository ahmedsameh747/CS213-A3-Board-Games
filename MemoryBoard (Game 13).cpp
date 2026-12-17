#include "MemoryBoard (Game 13).h"

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, ' ') {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, col)) {
        return false;
    }

    if (board[row][col] != ' ') {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    board[row][col] = symbol;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();

    
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] == symbol &&
            board[r][1] == symbol &&
            board[r][2] == symbol) {
            return true;
        }
    }

    
    for (int c = 0; c < 3; ++c) {
        if (board[0][c] == symbol &&
            board[1][c] == symbol &&
            board[2][c] == symbol) {
            return true;
        }
    }

    
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 9;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    
    std::vector<std::vector<char>> hidden(
        rows, std::vector<char>(columns, ' '));

    return hidden;
}
