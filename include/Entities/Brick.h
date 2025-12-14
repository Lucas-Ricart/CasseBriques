#pragma once

#include "Core/GameObject.h"

enum class BrickType {
    Normal,          // 4 PV - Rouge->Orange->Jaune->Vert
    Indestructible   // ∞ PV - Gris
};

class Brick : public GameObject {
private:
    int health;
    int maxHealth;
    BrickType type;
    bool destroyed;

public:
    Brick(const sf::Vector2f& pos, BrickType brickType, int initialHealth = 4);
    
    void takeDamage(int damage = 1);
    bool isDestroyed() const { return destroyed; }
    BrickType getType() const { return type; }
    int getHealth() const { return health; }
    
    void update(float dt) override;

private:
    void updateColor();
    sf::Color getColorForHealth();
};