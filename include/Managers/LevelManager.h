#pragma once

#include "Entities/Brick.h"
#include <vector>
#include <memory>
#include <string>

class LevelManager {
private:
    int currentLevel;
    
    static constexpr int ROWS = 10;
    static constexpr size_t COLS = 12;

public:
    LevelManager();
    
    std::vector<std::unique_ptr<Brick>> loadLevel(int level, float screenWidth);
    std::vector<std::unique_ptr<Brick>> loadFromFile(const std::string& filename, float screenWidth);
    
    int getCurrentLevel() const { return currentLevel; }
    void nextLevel() { currentLevel++; }
    void reset() { currentLevel = 1; }

private:
    std::vector<std::vector<int>> generateLevel(int level);
};