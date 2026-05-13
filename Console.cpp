// ==============================================
// Console.cpp
// ==============================================
#include "Console.h"
#include <windows.h>
#include <iostream>

void Console::Clear() {
    system("cls");
}

void Console::SetCursorVisible(bool visible) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void Console::SleepMs(int ms) {
    Sleep(ms);
}