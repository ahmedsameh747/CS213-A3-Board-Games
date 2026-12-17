#include "Diamond TicTacToe (Game 6).h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLANK) {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (std::abs(r - 2) + std::abs(c - 2) > 2) board[r][c] = WALL;
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

bool DiamondBoard::has_line(char s, int dr, int dc, int length) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            int count = 0;
            for (int k = 0; k < length; ++k) {
                int rr = r + k * dr;
                int cc = c + k * dc;
                if (in_bounds(rr, cc) && board[rr][cc] == s) ++count;
            }
            if (count == length) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int dr[4] = { 0, 1, 1,  1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int a = 0; a < 4; ++a) {
        for (int b = 0; b < 4; ++b) {
            if (a != b && has_line(s, dr[a], dc[a], 4) && has_line(s, dr[b], dc[b], 3)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

DiamondSmartPlayer::DiamondSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    char opp_symbol = (symbol == 'X') ? 'O' : 'X';

    // 1) if I can win, win.  2) if the opponent can win, block him.
    for (char s : { symbol, opp_symbol }) {
        bgf::Player<char> tester("Tester", s, bgf::PlayerType::AI);

        for (const auto& move : boardPtr->get_valid_moves(s)) {
            auto copy = boardPtr->clone();   // try the move on a copy
            copy->update_board(move);

            if (copy->is_win(tester)) return bgf::Move<char>(move.get_x(), move.get_y(), symbol);
        }
    }

    // 3) take the center if it is empty
    if (boardPtr->get_cell(2, 2) == ' ') return bgf::Move<char>(2, 2, symbol);

    // 4) otherwise take a random empty cell
    auto moves = boardPtr->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    return moves[std::rand() % moves.size()];
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const std::string labels[2] = { "Player X", "Player O" };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondSmartPlayer>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}