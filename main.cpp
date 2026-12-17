#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include "BoardGame_Framework.h"

// Ensure these #include paths match the exact header filenames in your folder:
#include "SUS_Game (Game 1).h"
#include "FourInARow (Game 2).h"
#include "5 x 5 TicTacToe (Game 3).h"
#include "Word TicTacToe (Game 4 ).h"
#include "Misere TicTacToe ( Game 5).h"
#include "Diamond TicTacToe (Game 6).h"
#include "4x4_XOgame (Game 7).h"
#include "Pyramid_XOgame (Game 8).h"
#include "NumericalTictactoe (Game 9).h"
#include "ObstaclesGame (Game 10).h"
#include "MemoryBoard (Game 13).h"
/**
 * Helper Console UI for 3x3 games that did not define a custom UI subclass
 * (Game 5: Misere Tic-Tac-Toe and Game 13: Memory Tic-Tac-Toe).
 */
class Standard3x3UI : public bgf::ConsoleUI<char> {
public:
    Standard3x3UI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        const char symbols[2] = { 'X', 'O' };
        const std::string labels[2] = { "Player X", "Player O" };

        for (int i = 0; i < 2; ++i) {
            std::string name = prompt_player_name(labels[i]);
            bgf::PlayerType type = prompt_player_type(labels[i]);

            if (type == bgf::PlayerType::AI) {
                std::cout << "No Smart AI implemented for this mode; defaulting to Random Computer.\n";
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
            else if (type == bgf::PlayerType::RANDOM) {
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
            else {
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
            }
        }
        return players;
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int r, c;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2): ";
        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(r, c, player.get_symbol());
    }
};

template <typename T>
void launch_game(std::shared_ptr<bgf::Board<T>> board, std::shared_ptr<bgf::UI<T>> ui) {
    auto players = ui->setup_players();
    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        std::cout << "\n========================================\n"
                  << "        BOARD GAME COLLECTION\n"
                  << "========================================\n"
                  << " 1. SUS Game\n"
                  << " 2. Four-in-a-Row\n"
                  << " 3. 5x5 Tic-Tac-Toe\n"
                  << " 4. Word Tic-Tac-Toe\n"
                  << " 5. Misere Tic-Tac-Toe\n"
                  << " 6. Diamond Tic-Tac-Toe\n"
                  << " 7. 4x4 Tic-Tac-Toe\n"
                  << " 8. Pyramid Tic-Tac-Toe\n"
                  << " 9. Numerical Tic-Tac-Toe\n"
                  << "10. Obstacles Tic-Tac-Toe\n"
                  << "11. Memory Tic-Tac-Toe (Game 13)\n"
                  << " 0. Exit\n"
                  << "========================================\n"
                  << "Select a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: // SUS Game
                launch_game<char>(
                    std::make_shared<SUSBoard>(),
                    std::make_shared<SUSUI>()
                );
                break;

            case 2: // Four-in-a-Row
                launch_game<char>(
                    std::make_shared<FourBoard>(),
                    std::make_shared<FourUI>()
                );
                break;

            case 3: // 5x5 Tic-Tac-Toe (namespace games)
                launch_game<char>(
                    std::make_shared<games::FiveByFiveBoard>(),
                    std::make_shared<games::FiveByFiveConsoleUI>()
                );
                break;

            case 4: // Word Tic-Tac-Toe (namespace games, loads dic.txt)
                launch_game<char>(
                    std::make_shared<games::WordBoard>("dic.txt"),
                    std::make_shared<games::WordConsoleUI>()
                );
                break;

            case 5: // Misere Tic-Tac-Toe
                launch_game<char>(
                    std::make_shared<MisereBoard>(),
                    std::make_shared<Standard3x3UI>()
                );
                break;

            case 6: // Diamond Tic-Tac-Toe
                launch_game<char>(
                    std::make_shared<DiamondBoard>(),
                    std::make_shared<DiamondConsoleUI>()
                );
                break;

            case 7: // 4x4 Tic-Tac-Toe
                launch_game<char>(
                    std::make_shared<Board_4x4>(),
                    std::make_shared<consoleUI_4X4>()
                );
                break;

            case 8: // Pyramid Tic-Tac-Toe
                launch_game<char>(
                    std::make_shared<Pyramid_Board>(),
                    std::make_shared<consoleUI_pyramid>()
                );
                break;

            case 9: // Numerical Tic-Tac-Toe (uses <int> instead of <char>)
                launch_game<int>(
                    std::make_shared<Numerical_board>(),
                    std::make_shared<Numerical_ConsoleUI>()
                );
                break;

            case 10: // Obstacles Tic-Tac-Toe
                launch_game<char>(
                    std::make_shared<ObstaclesBoard>(),
                    std::make_shared<ObstaclesUI>()
                );
                break;

            case 11: // Memory Tic-Tac-Toe (Game 13)
                launch_game<char>(
                    std::make_shared<MemoryBoard>(),
                    std::make_shared<Standard3x3UI>()
                );
                break;

            default:
                std::cout << "Invalid choice. Please select between 0 and 11.\n";
                break;
        }
    }

    return 0;
}