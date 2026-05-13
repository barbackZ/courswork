// ==============================================
// FileManager.cpp
// ==============================================
#include "FileManager.h"
#include "Game2048.h"
#include <fstream>
using namespace std;

bool FileManager::Save(const Game& game, const string& filename) {
    ofstream out(filename);
    if (!out) return false;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            out << game.getTile(i, j) << ' ';
        }
        out << '\n';
    }
    out << game.getScore();
    out.close();
    return true;
}

bool FileManager::Load(Game& game, const string& filename) {
    ifstream in(filename);
    if (!in) return false;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            int val;
            in >> val;
            if (in.fail()) return false;
            game.setTile(i, j, val);
        }
    }
    int sc;
    in >> sc;
    if (in.fail()) return false;
    game.setScore(sc);
    in.close();
    return true;
}