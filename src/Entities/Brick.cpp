#include "Entities/Brick.h"

Brick::Brick(const sf::Vector2f& pos, BrickType brickType, int initialHealth)
    : GameObject(pos, sf::Vector2f(60, 25), ShapeType::Rectangle),
      type(brickType), destroyed(false) {
    
    if (type == BrickType::Indestructible) {
        maxHealth = 999;
        health = 999;
    } else {
        maxHealth = initialHealth;
        health = initialHealth;
    }
    
    updateColor();
    setOutlineColor(sf::Color::White);
    setOutlineThickness(1.0f);
}

void Brick::takeDamage(int damage) {
    if (type == BrickType::Indestructible) return;
    
    health -= damage;
    if (health <= 0) {
        health = 0;
        destroyed = true;
        setActive(false);
    } else {
        updateColor();
    }
}

void Brick::update(float dt) {
    GameObject::update(dt);
}

void Brick::updateColor() {
    sf::Color color = getColorForHealth();
    setColor(color);
}

sf::Color Brick::getColorForHealth() {
    if (type == BrickType::Indestructible) {
        return sf::Color(105, 105, 105); // Gris
    }
    
    // Rouge -> Orange -> Jaune -> Vert
    switch (health) {
        case 4:
        default:
            return sf::Color::Red;      // 4 PV = Rouge
        case 3:
            return sf::Color(255, 165, 0); // 3 PV = Orange
        case 2:
            return sf::Color::Yellow;   // 2 PV = Jaune
        case 1:
            return sf::Color::Green;    // 1 PV = Vert
    }
}