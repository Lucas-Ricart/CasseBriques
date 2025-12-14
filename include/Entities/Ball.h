#pragma once

#include "Core/GameObject.h"

class Ball : public GameObject {
private:
    float speed;
    float baseSpeed; // ⬅️ Vitesse de base
    sf::Vector2f screenBounds;
    bool launched;
    float noContactTimer; // ⬅️ Timer sans contact
    static constexpr float NO_CONTACT_THRESHOLD = 8.0f;
    static constexpr float SPEED_BOOST = 1.2f;
    bool speedBoosted;

public:
    Ball(const sf::Vector2f& pos, float screenW, float screenH);
    
    void launch(const sf::Vector2f& direction);
    void reset(const sf::Vector2f& pos);
    
    void bounceHorizontal();
    void bounceVertical();
    void bounce(const sf::Vector2f& normal);
    void bounceOffPaddle(const sf::Vector2f& paddlePos, float paddleWidth);
    void bounceOffBrick(const sf::Vector2f& normal);
    
    void update(float dt) override;
    void resetContactTimer(); // ⬅️ Réinitialiser le timer
    
    bool isLaunched() const { return launched; }
    void setLaunched(bool state) { launched = state; }
    
    void setSpeed(float newSpeed);
    float getSpeed() const { return speed; }
    float getBaseSpeed() const { return baseSpeed; }

private:
    void checkWallCollisions();
    void updateNoContactTimer(float dt);
    sf::Vector2f normalize(const sf::Vector2f& vec);
};