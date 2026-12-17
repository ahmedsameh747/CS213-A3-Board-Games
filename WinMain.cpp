// Win32 GUI for all games. It only DRAWS and reads CLICKS.
// All game rules stay in the Board classes and GameEngine<T>.
#include <cctype>
#include <type_traits>
#include "BoardGame_Framework.h"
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
#include <windows.h>   // keep it after the game headers

using namespace bgf;

// How the player makes a move
enum Input {
    PLACE,  // click an empty cell
    TYPE,   // type a letter/number, then click a cell
    SLIDE   // click your piece, then click where it goes
};

// The window talks to this interface, so it does not care if a game uses char or int
class IGame {
public:
    virtual ~IGame() = default;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual bool typing() const = 0;
    virtual bool hidden(int r, int c) const = 0;
    virtual std::string cell(int r, int c) const = 0;
    virtual std::string info() const = 0;
    virtual void click(int r, int c, const std::string& typed) = 0;
};

template <typename T>
class Game : public IGame {
    std::shared_ptr<Board<T>> board;
    std::array<std::shared_ptr<Player<T>>, 2> players;
    GameEngine<T> engine;
    Input input;
    char wall;                  // cells outside the board shape
    int fromR = -1, fromC = -1; // selected piece (SLIDE only)
    bool invalid = false;

    bool over() const { return engine.get_status() != GameStatus::IN_PROGRESS; }

public:
    Game(std::shared_ptr<Board<T>> b, std::array<std::shared_ptr<Player<T>>, 2> p,
         Input in, char w)
        : board(b), players(p), engine(b, p), input(in), wall(w) {}

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }
    bool typing() const override { return input == TYPE; }

    bool hidden(int r, int c) const override {
        return wall != 0 && board->get_cell(r, c) == static_cast<T>(wall);
    }

    // Text written on one button
    std::string cell(int r, int c) const override {
        // get_display_matrix hides marks in Memory game; show them when it ends
        T v = over() ? board->get_board_matrix()[r][c] : board->get_display_matrix()[r][c];
        if (std::is_same<T, int>::value)
            return v == 0 ? "" : std::to_string(static_cast<int>(v));
        std::string s(1, static_cast<char>(v));
        if (s == "." || s == " ") return "";
        return (r == fromR && c == fromC) ? "[" + s + "]" : s;
    }

    // Text written above the board
    std::string info() const override {
        if (over()) return engine.get_status_message();
        const Player<T>& p = engine.get_current_player();
        std::string s = p.get_name() + "'s turn";
        if (input != TYPE) s += std::string(" (") + static_cast<char>(p.get_symbol()) + ")";
        return invalid ? "Invalid move! " + s : s;
    }

    void click(int r, int c, const std::string& typed) override {
        if (over()) return;
        T symbol = engine.get_current_player().get_symbol();

        if (input == TYPE) {
            if (typed.empty()) { invalid = true; return; }
            // Numerical: character to digit. Word: letter to capital.
            symbol = static_cast<T>(std::is_same<T, int>::value
                ? typed[0] - '0'
                : std::toupper(static_cast<unsigned char>(typed[0])));
        }

        if (input == SLIDE) {
            if (board->get_cell(r, c) == symbol) { fromR = r; fromC = c; return; }
            if (fromR < 0) return;
            invalid = !engine.submit_move(Move<T>(r, c, symbol, fromR, fromC));
            fromR = fromC = -1;
        }
        else {
            invalid = !engine.submit_move(Move<T>(r, c, symbol));
        }

        if (!invalid) engine.step_ai(); // does nothing if the next player is human
    }
};

// Creates a game. If bot is empty, player 2 is a human.
template <typename T>
std::unique_ptr<IGame> make(std::shared_ptr<Board<T>> board, T s1, T s2,
                            std::shared_ptr<Player<T>> bot,
                            Input input = PLACE, char wall = 0) {
    // SUS board depends on these exact names
    auto p1 = std::make_shared<Player<T>>("Player 1", s1, PlayerType::HUMAN);
    if (!bot) bot = std::make_shared<Player<T>>("Player 2", s2, PlayerType::HUMAN);
    std::array<std::shared_ptr<Player<T>>, 2> players = { p1, bot };
    return std::make_unique<Game<T>>(board, players, input, wall);
}

const char* NAMES[11] = {
    "SUS", "Four in a Row", "5x5", "Word (type a letter)", "Misere", "Diamond",
    "4x4 (move pieces)", "Pyramid", "Numerical (P1 odd, P2 even)",
    "Obstacles (2 players)", "Memory (2 players)"
};

// Who plays as player 2 (same choices as the console)
enum Opponent { VS_HUMAN, VS_RANDOM, VS_SMART };

// Returns the computer player, or empty for a human
template <typename T>
std::shared_ptr<Player<T>> choose(int opponent, T symbol,
                                  std::shared_ptr<Player<T>> smart = nullptr) {
    if (opponent == VS_HUMAN) return nullptr;
    if (opponent == VS_SMART && smart) return smart;
    // Random, also used when the game has no Smart AI
    return std::make_shared<RandomPlayer<T>>("Computer", symbol);
}

// The only place to edit when you add a new game
std::unique_ptr<IGame> createGame(int id, int opp) {
    using std::make_shared;
    switch (id) {
    case 0: return make<char>(make_shared<SUSBoard>(), 'S', 'U',
                choose<char>(opp, 'U', make_shared<SUSSmartAI>("AI", 'U')));
    case 1: return make<char>(make_shared<FourBoard>(), 'X', 'O',
                choose<char>(opp, 'O', make_shared<FourSmartAI>("AI", 'O')));
    case 2: return make<char>(make_shared<games::FiveByFiveBoard>(), 'X', 'O',
                choose<char>(opp, 'O', make_shared<games::FiveByFiveSmartAI>("Computer", 'O')));
    case 3: return make<char>(make_shared<games::WordBoard>("dic.txt"), 'X', 'O',
                choose<char>(opp, 'O', make_shared<games::WordSmartAI>("Computer", 'O')), TYPE);
    case 4: return make<char>(make_shared<MisereBoard>(), 'X', 'O',
                choose<char>(opp, 'O', make_shared<MisereSmartPlayer>("Computer", 'O')));
    case 5: return make<char>(make_shared<DiamondBoard>(), 'X', 'O',
                choose<char>(opp, 'O', make_shared<DiamondSmartPlayer>("Computer", 'O')), PLACE, '#');
    case 6: return make<char>(make_shared<Board_4x4>(), 'X', 'O',
                choose<char>(opp, 'O'), SLIDE);
    case 7: return make<char>(make_shared<Pyramid_Board>(), 'X', 'O',
                choose<char>(opp, 'O'), PLACE, '-');
    case 8: return make<int>(make_shared<Numerical_board>(), 3, 3,
                choose<int>(opp, 3), TYPE);
    case 9: return make<char>(make_shared<ObstaclesBoard>(), 'X', 'O', nullptr);
    default: return make<char>(make_shared<MemoryBoard>(), 'X', 'O', nullptr);
    }
}

// ---------------- Window ----------------
HWND window, statusText, inputBox;
std::vector<HWND> cells;
std::unique_ptr<IGame> game;

// Creates one control (button, text, edit box) inside the window
HWND add(const char* type, const char* text, int x, int y, int w, int h,
         int id, DWORD style = 0) {
    return CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h,
                         window, (HMENU)(INT_PTR)id, nullptr, nullptr);
}

void clearWindow() {
    while (HWND child = GetWindow(window, GW_CHILD)) DestroyWindow(child);
}

int opponent = VS_SMART; // remembered between games

void showMenu() {
    clearWindow();
    add("STATIC", "Player 2:", 15, 18, 70, 20, 0);
    add("BUTTON", "Human", 90, 15, 80, 25, 300, BS_AUTORADIOBUTTON | WS_GROUP);
    add("BUTTON", "Random computer", 175, 15, 160, 25, 301, BS_AUTORADIOBUTTON);
    add("BUTTON", "Smart AI", 345, 15, 100, 25, 302, BS_AUTORADIOBUTTON);
    CheckDlgButton(window, 300 + opponent, BST_CHECKED);
    for (int i = 0; i < 11; i++)
        add("BUTTON", NAMES[i], 100, 50 + i * 43, 280, 36, 100 + i);
}

// Redraws the board after every click
void refresh() {
    for (int i = 0; i < (int)cells.size(); i++) {
        int r = i / game->cols(), c = i % game->cols();
        SetWindowTextA(cells[i], game->cell(r, c).c_str());
        ShowWindow(cells[i], game->hidden(r, c) ? SW_HIDE : SW_SHOW);
    }
    SetWindowTextA(statusText, game->info().c_str());
    if (inputBox) SetWindowTextA(inputBox, "");
}

void showGame() {
    clearWindow();
    cells.clear();
    statusText = add("STATIC", "", 20, 15, 440, 25, 0);
    inputBox = game->typing() ? add("EDIT", "", 20, 50, 60, 28, 0, WS_BORDER) : nullptr;
    for (int r = 0; r < game->rows(); r++)
        for (int c = 0; c < game->cols(); c++)
            cells.push_back(add("BUTTON", "", 20 + c * 62, 90 + r * 62, 60, 60,
                                1000 + r * game->cols() + c));
    add("BUTTON", "Back to menu", 20, 490, 140, 32, 201);
    refresh();
}

// Windows calls this function for every event
LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    if (msg == WM_COMMAND && HIWORD(wp) == BN_CLICKED) {
        int id = LOWORD(wp);
        if (id >= 1000) {                        // a board cell
            char typed[4] = "";
            if (inputBox) GetWindowTextA(inputBox, typed, 4);
            game->click((id - 1000) / game->cols(), (id - 1000) % game->cols(), typed);
            refresh();
        }
        else if (id == 201) showMenu();          // back
        else if (id >= 100 && id < 111) {        // a game in the menu
            for (int i = 0; i < 3; i++)
                if (IsDlgButtonChecked(h, 300 + i) == BST_CHECKED) opponent = i;
            game = createGame(id - 100, opponent);
            showGame();
        }
        return 0;
    }
    return DefWindowProcA(h, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = "Games";
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    window = CreateWindowA("Games", "Board Games",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 590, nullptr, nullptr, instance, nullptr);
    showMenu();

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) { // wait for events until the window closes
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
