@echo off
cd /d "%~dp0"
g++ -std=c++17 WinMain.cpp "SUS_Game (Game 1).cpp" "FourInARow (Game 2).cpp" "5 x 5 TicTacToe (Game 3).cpp" "Word TicTacToe (Game 4 ).cpp" "Misere TicTacToe ( Game 5).cpp" "Diamond TicTacToe (Game 6).cpp" "4x4_XOgame (Game 7).cpp" "Pyramid_XOgame (Game 8).cpp" "NumericalTictactoe (Game 9).cpp" "ObstaclesGame (Game 10).cpp" "MemoryBoard (Game 13).cpp" -o GameGUI.exe -mwindows -static
if %errorlevel%==0 start "" GameGUI.exe
pause
