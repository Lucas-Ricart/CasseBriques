#include "Canon.h"
#include <cmath>

Canon::Canon(float screenWidth, float screenHeight) 
    : GameObject(sf::Vector2f(screenWidth / 2.0f, screenHeight - 50.0f), 
                 sf::Vector2f(60.0f, 20.0f), 
                 ShapeType::RECTANGLE, 
                 sf::Color::Blue),
      direction(0.0f, -1.0f), canShoot(true), shootCooldown(0.0f) {
}

void Canon::update(float deltaTime) {
    // Appel de la méthode parent
    GameObject::update(deltaTime);
    
    // Gestion du cooldown de tir
    if (!canShoot) {
        shootCooldown -= deltaTime;
        if (shootCooldown <= 0.0f) {
            canShoot = true;
            shootCooldown = 0.0f;
        }
    }
}

void Canon::aimAt(const sf::Vector2f& targetPosition) {
    float angle = calculateAngleToTarget(targetPosition);
    setRotation(angle * 180.0f / M_PI);  // Conversion radians -> degrés
    
    // Calcul du vecteur direction normalisé
    sf::Vector2f diff = targetPosition - position;
    float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    
    if (length > 0.0f) {
        direction.x = diff.x / length;
        direction.y = diff.y / length;
    }
}

void Canon::shoot() {
    if (canShoot) {
        canShoot = false;
        shootCooldown = SHOOT_DELAY;
    }
}

sf::Vector2f Canon::getBulletSpawnPosition() const {
    // Position à l'extrémité du canon dans sa direction de tir
    float canonLength = size.x / 2.0f;
    sf::Vector2f spawnPos;
    spawnPos.x = position.x + direction.x * canonLength;
    spawnPos.y = position.y + direction.y * canonLength;
    return spawnPos;
}

float Canon::calculateAngleToTarget(const sf::Vector2f& target) const {
    sf::Vector2f diff = target - position;
    return std::atan2(diff.y, diff.x);
}