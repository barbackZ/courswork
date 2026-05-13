#include <iostream>
#include <conio.h>    // для kbhit() и getch() в MinGW
#include <windows.h>  // для SetConsoleOutputCP, SetConsoleCP и работы с консолью
#include "Game2048.h"
#include "FileManager.h"
#include "Console.h"

void ShowMenu() {
    Console::Clear();
    std::cout << "================ 2048 ================\n";
    std::cout << "|         1. New Game                |\n";
    std::cout << "|         2. Load Game              |\n";
    std::cout << "|         3. Exit                   |\n";
    std::cout << "=====================================\n";
    std::cout << "Choose: ";
}

int main() {
    Console::SetCursorVisible(false);
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    while (true) {
        ShowMenu();
        char ch = getch();  // без подчёркивания для MinGW
        switch (ch) {
            case '1': {
                Game game;
                game.run();
                break;
            }
            case '2': {
                Game game;
                if (FileManager::Load(game, "save.txt")) {
                    game.run();
                } else {
                    std::cout << "\nLoad failed! Check save file.\n";
                    std::cout << "Press any key...";
                    getch();
                }
                break;
            }
            case '3':
                return 0;
            default:
                break;
        }
    }
}