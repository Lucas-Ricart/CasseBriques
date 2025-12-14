#include "Managers/LevelManager.h"
#include <fstream>
#include <random>
#include <iostream>

LevelManager::LevelManager() : currentLevel(1) {}

std::vector<std::unique_ptr<Brick>> LevelManager::loadLevel(int level, float screenWidth) {
    std::vector<std::unique_ptr<Brick>> bricks;
    auto layout = generateLevel(level);
    
    float brickWidth = 60.0f;
    float brickHeight = 25.0f;
    float spacing = 5.0f; // Espacement de 5 pixels
    
    size_t cols = COLS;
    float totalWidth = cols * (brickWidth + spacing) - spacing;
    float offsetX = (screenWidth - totalWidth) / 2.0f + brickWidth / 2.0f;
    float offsetY = 80.0f;
    
    for (size_t row = 0; row < layout.size(); row++) {
        for (size_t col = 0; col < layout[row].size(); col++) {
            int healthValue = layout[row][col];
            
            if (healthValue > 0) {
                float x = offsetX + col * (brickWidth + spacing);
                float y = offsetY + row * (brickHeight + spacing);
                
                BrickType type = (healthValue == 999) ? BrickType::Indestructible : BrickType::Normal;
                auto brick = std::make_unique<Brick>(sf::Vector2f(x, y), type, healthValue);
                bricks.push_back(std::move(brick));
            }
        }
    }
    
    return bricks;
}

std::vector<std::vector<int>> LevelManager::generateLevel(int level) {
    std::vector<std::vector<int>> layout;
    std::random_device rd;
    std::mt19937 gen(rd());
    
    int rows = std::min(5 + level, ROWS);
    std::uniform_real_distribution<> dist(0.0, 1.0);
    std::uniform_int_distribution<> healthDist(1, 4);
    
    for (int r = 0; r < rows; r++) {
        std::vector<int> row;
        for (size_t c = 0; c < COLS; c++) {
            double chance = dist(gen);
            
            if (chance < 0.15) {
                row.push_back(0); // Vide
            } else if (level >= 3 && chance > 0.95) {
                row.push_back(999); // Indestructible
            } else {
                // Santé aléatoire entre 1 et 4
                int health = healthDist(gen);
                row.push_back(health);
            }
        }
        layout.push_back(row);
    }
    
    return layout;
}

std::vector<std::unique_ptr<Brick>> LevelManager::loadFromFile(
    const std::string& filename, float screenWidth) {
    
    std::vector<std::unique_ptr<Brick>> bricks;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Impossible d'ouvrir " << filename << std::endl;
        return loadLevel(currentLevel, screenWidth);
    }
    
    std::vector<std::vector<int>> layout;
    std::string line;
    
    while (std::getline(file, line) && layout.size() < ROWS) {
        std::vector<int> row;
        for (char c : line) {
            if (c >= '0' && c <= '4') {
                row.push_back(c - '0');
            } else if (c == 'I' || c == 'i') {
                row.push_back(999);
            } else {
                row.push_back(0);
            }
            if (row.size() >= COLS) break;
        }
        while (row.size() < COLS) row.push_back(0);
        layout.push_back(row);
    }
    
    file.close();
    
    // Créer les briques
    float brickWidth = 60.0f;
    float brickHeight = 25.0f;
    float spacing = 5.0f;
    float totalWidth = COLS * (brickWidth + spacing) - spacing;
    float offsetX = (screenWidth - totalWidth) / 2.0f + brickWidth / 2.0f;
    float offsetY = 80.0f;
    
    for (size_t row = 0; row < layout.size(); row++) {
        for (size_t col = 0; col < layout[row].size(); col++) {
            int healthValue = layout[row][col];
            
            if (healthValue > 0) {
                float x = offsetX + col * (brickWidth + spacing);
                float y = offsetY + row * (brickHeight + spacing);
                
                BrickType type = (healthValue == 999) ? BrickType::Indestructible : BrickType::Normal;
                auto brick = std::make_unique<Brick>(sf::Vector2f(x, y), type, healthValue);
                bricks.push_back(std::move(brick));
            }
        }
    }
    
    return bricks;
}