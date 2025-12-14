#pragma once

#include "Core/GameObject.h"

class Paddle : public GameObject {
private:
    float speed;
    float minX;
    float maxX;
    float screenWidth;
    float normalWidth;
    float currentWidth;

public:
    Paddle(const sf::Vector2f& pos, float screenWidth);
    
    void moveLeft(float dt);
    void moveRight(float dt);
    void setMousePosition(float mouseX);
    
    void expand();
    void shrink();
    void resetSize();
    
    void update(float dt) override;

private:
    void updateBounds();
};