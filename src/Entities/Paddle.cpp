#include "Entities/Paddle.h"
#include <algorithm>

Paddle::Paddle(const sf::Vector2f& pos, float scrWidth)
    : GameObject(pos, sf::Vector2f(120, 20), ShapeType::Rectangle),
      speed(600.0f), screenWidth(scrWidth), normalWidth(120.0f), currentWidth(120.0f) {
    
    setColor(sf::Color::Blue);
    setOutlineColor(sf::Color::Cyan);
    setOutlineThickness(2.0f);
    
    updateBounds();
}

void Paddle::moveLeft(float dt) {
    sf::Vector2f pos = getPosition();
    pos.x -= speed * dt;
    pos.x = std::max(minX, pos.x);
    setPosition(pos);
}

void Paddle::moveRight(float dt) {
    sf::Vector2f pos = getPosition();
    pos.x += speed * dt;
    pos.x = std::min(maxX, pos.x);
    setPosition(pos);
}

void Paddle::setMousePosition(float mouseX) {
    sf::Vector2f pos = getPosition();
    pos.x = std::max(minX, std::min(maxX, mouseX));
    setPosition(pos);
}

void Paddle::expand() {
    currentWidth = normalWidth * 1.5f;
    sf::Vector2f newSize(currentWidth, 20);
    setSize(newSize);
    updateBounds();
}

void Paddle::shrink() {
    currentWidth = normalWidth * 0.6f;
    sf::Vector2f newSize(currentWidth, 20);
    setSize(newSize);
    updateBounds();
}

void Paddle::resetSize() {
    currentWidth = normalWidth;
    sf::Vector2f newSize(currentWidth, 20);
    setSize(newSize);
    updateBounds();
}

void Paddle::update(float dt) {
    GameObject::update(dt);
}

void Paddle::updateBounds() {
    minX = currentWidth / 2.0f + 10.0f;
    maxX = screenWidth - currentWidth / 2.0f - 10.0f;
    
    // Ajuster position si hors limites
    sf::Vector2f pos = getPosition();
    pos.x = std::max(minX, std::min(maxX, pos.x));
    setPosition(pos);
}