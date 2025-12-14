#pragma once

#include <string>
#include <vector>
#include <fstream>

struct HighScore {
    std::string name;
    int score;
    
    HighScore(const std::string& n = "------", int s = 0) : name(n), score(s) {}
};

class HighScoreManager {
private:
    std::vector<HighScore> scores;
    std::string filename;
    static constexpr int MAX_SCORES = 9; // ⬅️ MAX 9 SCORES

public:
    HighScoreManager(const std::string& file = "highscores.dat");
    
    void load();
    void save();
    
    bool isHighScore(int score) const;
    void addScore(const std::string& name, int score);
    
    const std::vector<HighScore>& getScores() const { return scores; }
    int getLowestScore() const;
};