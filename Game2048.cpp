#include "Game2048.h"
#include "FileManager.h"
#include "Console.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <conio.h>   // для kbhit(), getch()

Game::Game() {
    init();
}

void Game::init() {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            board[i][j] = 0;
    score = 0;
    win = false;
    lose = false;
    winShown = false;
    srand(static_cast<unsigned>(time(0)));
    addRandomTile();
    addRandomTile();
}

void Game::addRandomTile() {
    struct { int r, c; } empty[16];
    int cnt = 0;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (board[i][j] == 0) {
                empty[cnt].r = i;
                empty[cnt].c = j;
                ++cnt;
            }
    if (cnt > 0) {
        int idx = rand() % cnt;
        int r = empty[idx].r, c = empty[idx].c;
        board[r][c] = (rand() % 10 == 0) ? 4 : 2;
    }
}

bool Game::canMove() {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == 0) return true;
            if (j < 3 && board[i][j] == board[i][j + 1]) return true;
            if (i < 3 && board[i][j] == board[i + 1][j]) return true;
        }
    return false;
}

void Game::slideLine(int* line) {
    int pos = 0;
    for (int i = 0; i < 4; ++i) {
        if (line[i] != 0) {
            if (i != pos) {
                line[pos] = line[i];
                line[i] = 0;
            }
            ++pos;
        }
    }
}

void Game::mergeLine(int* line) {
    for (int i = 0; i < 3; ++i) {
        if (line[i] != 0 && line[i] == line[i + 1]) {
            line[i] *= 2;
            score += line[i];
            line[i + 1] = 0;
            if (line[i] == 2048) win = true;
            ++i;
        }
    }
}

bool Game::moveTiles(Direction dir) {
    int prev[4][4];
    copyBoard(prev);
    if (dir == Direction::LEFT) {
        for (int r = 0; r < 4; ++r) {
            slideLine(board[r]);
            mergeLine(board[r]);
            slideLine(board[r]);
        }
    } else if (dir == Direction::RIGHT) {
        for (int r = 0; r < 4; ++r) {
            int reversed[4];
            for (int c = 0; c < 4; ++c) reversed[3 - c] = board[r][c];
            slideLine(reversed);
            mergeLine(reversed);
            slideLine(reversed);
            for (int c = 0; c < 4; ++c) board[r][c] = reversed[3 - c];
        }
    } else if (dir == Direction::UP) {
        for (int c = 0; c < 4; ++c) {
            int col[4];
            for (int r = 0; r < 4; ++r) col[r] = board[r][c];
            slideLine(col);
            mergeLine(col);
            slideLine(col);
            for (int r = 0; r < 4; ++r) board[r][c] = col[r];
        }
    } else if (dir == Direction::DOWN) {
        for (int c = 0; c < 4; ++c) {
            int col[4];
            for (int r = 0; r < 4; ++r) col[3 - r] = board[r][c];
            slideLine(col);
            mergeLine(col);
            slideLine(col);
            for (int r = 0; r < 4; ++r) board[r][c] = col[3 - r];
        }
    }
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (board[i][j] != prev[i][j]) return true;
    return false;
}

void Game::copyBoard(int dest[4][4]) const {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            dest[i][j] = board[i][j];
}

int Game::getScore() const { return score; }
int Game::getTile(int r, int c) const { return board[r][c]; }
void Game::setTile(int r, int c, int val) { board[r][c] = val; }
void Game::setScore(int s) { score = s; }
void Game::draw() const {
    Console::Clear();
    std::cout << "Score: " << score << "\n\n";
    for (int i = 0; i < 4; ++i) {
        std::cout << "+------+------+------+------+\n";
        for (int j = 0; j < 4; ++j) {
            std::cout << "| ";
            if (board[i][j])
                std::cout << std::setw(4) << board[i][j] << ' ';
            else
                std::cout << "      ";
        }
        std::cout << "|\n";
    }
    std::cout << "+------+------+------+------+\n";
    if (win && !winShown) {
        std::cout << "Congrats! You reached 2048! Continue? (y/n): ";
    } else if (lose) {
        std::cout << "Game over! Press 'r' to return to menu.\n";
    } else {
        std::cout << "Arrows/WASD - move, Q - save & quit, M - menu.\n";
    }
}

Direction Game::input() {
    while (true) {
        if (kbhit()) {
            int ch = getch();
            if (ch == 224) {
                ch = getch();
                switch (ch) {
                case 72: return Direction::UP;
                case 80: return Direction::DOWN;
                case 75: return Direction::LEFT;
                case 77: return Direction::RIGHT;
                default: return Direction::NONE;
                }
            } else {
                ch = tolower(ch);
                switch (ch) {
                case 'w': return Direction::UP;
                case 'a': return Direction::LEFT;
                case 's': return Direction::DOWN;
                case 'd': return Direction::RIGHT;
                case 'q':
                    FileManager::Save(*this, "save.txt");
                    return Direction::NONE;
                case 'm':
                    return Direction::NONE;
                default: return Direction::NONE;
                }
            }
        }
    }
}

void Game::move(Direction dir) {
    if (dir == Direction::NONE) return;
    if (moveTiles(dir)) {
        addRandomTile();
        if (!canMove()) {
            lose = true;
        }
    }
}

void Game::run() {
    while (!lose && !(win && !winShown)) {
        draw();
        if (win && !winShown) {
            char ans = getch();
            if (ans == 'y' || ans == 'Y') {
                winShown = true;
                win = false;
            } else {
                break;
            }
            continue;
        }
        if (lose) {
            draw();
            char r = getch();
            if (r == 'r' || r == 'R') {
                init();
            } else {
                break;
            }
            continue;
        }
        Direction dir = input();
        if (dir == Direction::NONE) {
            continue;
        } else {
            move(dir);
        }
    }
}