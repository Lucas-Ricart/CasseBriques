#pragma once

#include "Core/GameObject.h"

enum class PowerUpType {
    MultiBall,      // 3 balles supplémentaires
    ExpandPaddle,   // Raquette plus grande
    ShrinkPaddle,   // Raquette plus petite (malus)
    SlowBall,       // Balle plus lente
    FastBall,       // Balle plus rapide (malus)
    Shield,         // Barrière en bas de l'écran
    Canon           // Tir de balles depuis le paddle
};

class PowerUp : public GameObject {
private:
    PowerUpType type;
    float fallSpeed;
    float duration;

public:
    PowerUp(const sf::Vector2f& pos, PowerUpType powerType);
    
    void update(float dt) override;
    
    PowerUpType getType() const { return type; }
    float getDuration() const { return duration; }

private:
    sf::Color getColorForType(PowerUpType type);
};