#include "Entities/PowerUp.h"

PowerUp::PowerUp(const sf::Vector2f& pos, PowerUpType powerType)
    : GameObject(pos, sf::Vector2f(25, 25), ShapeType::Circle),
      type(powerType), fallSpeed(150.0f) {
    
    // Durées des effets
    switch (type) {
        case PowerUpType::MultiBall: duration = 0.0f; break; // Instantané
        case PowerUpType::ExpandPaddle: duration = 15.0f; break;
        case PowerUpType::ShrinkPaddle: duration = 10.0f; break;
        case PowerUpType::SlowBall: duration = 12.0f; break;
        case PowerUpType::FastBall: duration = 8.0f; break;
        case PowerUpType::Shield: duration = 10.0f; break;
        case PowerUpType::Canon: duration = 3.0f; break;
    }
    
    setColor(getColorForType(type));
    setOutlineColor(sf::Color::White);
    setOutlineThickness(2.0f);
}

void PowerUp::update(float dt) {
    sf::Vector2f pos = getPosition();
    pos.y += fallSpeed * dt;
    setPosition(pos);
    
    // Désactiver si sort de l'écran
    if (pos.y > 800) {
        setActive(false);
    }
}

sf::Color PowerUp::getColorForType(PowerUpType type) {
    switch (type) {
        case PowerUpType::MultiBall: return sf::Color::Cyan;
        case PowerUpType::ExpandPaddle: return sf::Color::Green;
        case PowerUpType::ShrinkPaddle: return sf::Color::Red;
        case PowerUpType::SlowBall: return sf::Color::Blue;
        case PowerUpType::FastBall: return sf::Color::Magenta;
        case PowerUpType::Shield: return sf::Color::Yellow;
        case PowerUpType::Canon: return sf::Color(255, 128, 0); // Orange
        default: return sf::Color::White;
    }
}