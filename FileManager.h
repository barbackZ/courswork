// ==============================================
// FileManager.h
// ==============================================
#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <string>
class Game;
class FileManager {
public:
    static bool Save(const Game& game, const std::string& filename);
    static bool Load(Game& game, const std::string& filename);
};
#endif