// ==============================================
// Game2048.h
// ==============================================
#ifndef GAME2048_H
#define GAME2048_H

enum class Direction { UP, DOWN, LEFT, RIGHT, NONE };

class Game {
    int board[4][4];
    int score;
    bool win;
    bool lose;
    bool winShown;   // победное сообщение уже было показано

    void addRandomTile();
    bool canMove();
    void slideLine(int* line);
    void mergeLine(int* line);
    bool moveTiles(Direction dir);
    void copyBoard(int dest[4][4]) const;
public:
    Game();
    void init();
    int getScore() const;
    int getTile(int r, int c) const;
    void setTile(int r, int c, int val);
    void setScore(int s);
    void draw() const;
    Direction input();
    void move(Direction dir);
    void run();
};

#endif