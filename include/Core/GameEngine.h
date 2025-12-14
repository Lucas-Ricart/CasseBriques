// include/Core/GameEngine.h
#pragma once

#include <SFML/Graphics.hpp>

/**
 * @brief Classe de base optionnelle pour un moteur de jeu
 * Note: Dans ce projet, la logique est directement dans CasseBriquesGame
 */
class GameEngine {
protected:
    sf::RenderWindow* window;
    bool running;
    sf::Clock clock;

public:
    GameEngine(sf::RenderWindow* win) : window(win), running(false) {}
    virtual ~GameEngine() = default;

    virtual void initialize() = 0;
    virtual void handleEvents() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    
    void start() {
        running = true;
        clock.restart();
    }
    
    void stop() {
        running = false;
    }
    
    bool isRunning() const {
        return running;
    }
    
    float getDeltaTime() {
        return clock.restart().asSeconds();
    }
};