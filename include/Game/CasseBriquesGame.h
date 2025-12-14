#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <map>

#include "Core/InputManager.h"
#include "Managers/LevelManager.h"
#include "Managers/ParticleSystem.h"
#include "Managers/HighScoreManager.h"
#include "UI/Button.h"
#include "UI/NameEntryMenu.h"
#include "Entities/Paddle.h"
#include "Entities/Ball.h"
#include "Entities/Brick.h"
#include "Entities/PowerUp.h"

class CasseBriquesGame {
private:
    sf::RenderWindow window;
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<LevelManager> levelManager;
    std::unique_ptr<ParticleSystem> particleSystem;
    std::unique_ptr<HighScoreManager> highScoreManager;
    std::unique_ptr<NameEntryMenu> nameEntryMenu;
    
    std::unique_ptr<Paddle> paddle;
    std::vector<std::unique_ptr<Ball>> balls;
    std::vector<std::unique_ptr<Brick>> bricks;
    std::vector<std::unique_ptr<PowerUp>> powerups;
    
    // Boutons
    std::vector<std::unique_ptr<Button>> menuButtons;
    std::vector<std::unique_ptr<Button>> pauseButtons;
    std::unique_ptr<Button> validateButton;
    
    // Effets actifs
    struct ActiveEffect {
        float timer;
        float originalValue;
    };
    std::map<PowerUpType, ActiveEffect> activeEffects;
    bool shieldActive;
    bool canonActive;
    float canonShootTimer;
    sf::RectangleShape shield;
    
    enum class GameState {
        Menu,
        Playing,
        Paused,
        GameOver,
        Victory,
        HighScores,
        EnterName,
        WaitingForLaunch
    };
    
    GameState state;
    int score;
    int lives;
    int currentLevel;
    
    sf::Text textScore;
    sf::Text textLives;
    sf::Text textLevel;
    sf::Text textTitle;
    sf::Text textInstructions;
    
    static constexpr float SCREEN_WIDTH = 1024.0f;
    static constexpr float SCREEN_HEIGHT = 768.0f;
    static constexpr int INITIAL_LIVES = 3;

public:
    CasseBriquesGame();
    void run();

private:
    // Initialisation
    void initialize();
    void setupCallbacks();
    void loadAssets();
    void createMenuButtons();
    void createPauseButtons();
    void setupTexts(sf::Font* font);
    void setupNameEntryUI(sf::Font* font);
    
    // Gestion des événements
    void handleEvents();
    void handleMouseMove(const sf::Vector2f& mousePos);
    void handleMouseClick(const sf::Vector2f& mousePos);
    
    // Mise à jour
    void update(float dt);
    void updatePlaying(float dt);
    void updatePaddle(float dt);
    void updateCanon(float dt);
    void updateBalls(float dt);
    void updateBricks(float dt);
    void updatePowerUps(float dt);
    void updateActiveEffects(float dt);
    
    // Collisions
    void checkCollisions();
    
    // Logique de jeu
    bool isLevelComplete();
    void startGame();
    void nextLevel();
    void resetLevel();
    void loseLife();
    void addScore(int points);
    void launchBall();
    void spawnPowerUp(const sf::Vector2f& pos);
    void activatePowerUp(PowerUpType type);
    void deactivateEffect(PowerUpType type);
    void checkHighScore();
    void returnToMenu();
    
    // Rendu
    void render();
    void drawMenu();
    void drawPlaying();
    void drawPaused();
    void drawGameOver();
    void drawHighScores();
    void drawEnterName();
    void drawUI();
    void drawCustomCursor();
    void drawAimLine();
    bool shouldShowAimLine();
    
    void centerText(sf::Text& text, float y);
};