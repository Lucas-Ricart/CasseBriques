#include "Managers/HighScoreManager.h"
#include <algorithm>
#include <iostream>

HighScoreManager::HighScoreManager(const std::string& file) : filename(file) {
    // Initialiser avec des scores vides
    for (int i = 0; i < MAX_SCORES; i++) {
        scores.push_back(HighScore("------", 0));
    }
    load();
}

void HighScoreManager::load() {
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    scores.clear();
    std::string name;
    int score;
    
    while (file >> name >> score && scores.size() < MAX_SCORES) {
        scores.push_back(HighScore(name, score));
    }
    
    // Remplir si moins de 10
    while (scores.size() < MAX_SCORES) {
        scores.push_back(HighScore("------", 0));
    }
    
    file.close();
}

void HighScoreManager::save() {
    std::ofstream file(filename);
    if (!file.is_open()) return;
    
    for (const auto& hs : scores) {
        file << hs.name << " " << hs.score << "\n";
    }
    
    file.close();
}

bool HighScoreManager::isHighScore(int score) const {
    return score > getLowestScore();
}

void HighScoreManager::addScore(const std::string& name, int score) {
    scores.push_back(HighScore(name, score));
    
    // Trier par score décroissant
    std::sort(scores.begin(), scores.end(), 
        [](const HighScore& a, const HighScore& b) {
            return a.score > b.score;
        });
    
    // Garder seulement les 9 meilleurs
    if (scores.size() > MAX_SCORES) {
        scores.resize(MAX_SCORES);
    }
    
    save();
}

int HighScoreManager::getLowestScore() const {
    if (scores.empty()) return 0;
    return scores.back().score;
}