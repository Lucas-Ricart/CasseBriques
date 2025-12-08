#include "Balle.h"
#include <cmath>

Balle::Balle(const sf::Vector2f& startPos, const sf::Vector2f& direction, 
             float screenWidth, float screenHeight)
    : GameObject(startPos, sf::Vector2f(RADIUS * 2, RADIUS * 2), 
                 ShapeType::CIRCLE, sf::Color::Yellow),
      speed(DEFAULT_SPEED), isActive(true), screenBounds(screenWidth, screenHeight) {
    
    // Normaliser et appliquer la direction avec la vitesse
    sf::Vector2f normalizedDir = normalize(direction);
    setVelocity(sf::Vector2f(normalizedDir.x * speed, normalizedDir.y * speed));
}

void Balle::update(float deltaTime) {
    if (!isActive) return;
    
    // Appel de la méthode parent pour le déplacement
    GameObject::update(deltaTime);
    
    // Vérification des collisions avec les murs
    checkWallCollisions();
}

void Balle::bounceHorizontal() {
    velocity.x = -velocity.x;
    setVelocity(velocity);
}

void Balle::bounceVertical() {
    velocity.y = -velocity.y;
    setVelocity(velocity);
}

void Balle::bounce(const sf::Vector2f& normal) {
    // Réflexion selon la normale : v' = v - 2(v·n)n
    sf::Vector2f normalizedNormal = normalize(normal);
    float dotProduct = velocity.x * normalizedNormal.x + velocity.y * normalizedNormal.y;
    
    sf::Vector2f newVelocity;
    newVelocity.x = velocity.x - 2 * dotProduct * normalizedNormal.x;
    newVelocity.y = velocity.y - 2 * dotProduct * normalizedNormal.y;
    
    setVelocity(newVelocity);
}

void Balle::setSpeed(float newSpeed) {
    speed = newSpeed;
    // Maintenir la direction mais changer la magnitude
    sf::Vector2f currentDir = normalize(velocity);
    setVelocity(sf::Vector2f(currentDir.x * speed, currentDir.y * speed));
}

void Balle::checkWallCollisions() {
    bool bounced = false;
    
    // Collision avec les murs gauche et droit
    if (position.x - RADIUS <= 0 || position.x + RADIUS >= screenBounds.x) {
        bounceHorizontal();
        bounced = true;
        
        // Correction de position pour éviter de rester coincé dans le mur
        if (position.x - RADIUS <= 0) {
            setPosition(sf::Vector2f(RADIUS, position.y));
        } else {
            setPosition(sf::Vector2f(screenBounds.x - RADIUS, position.y));
        }
    }
    
    // Collision avec le mur du haut
    if (position.y - RADIUS <= 0) {
        bounceVertical();
        setPosition(sf::Vector2f(position.x, RADIUS));
        bounced = true;
    }
    
    // Sortie par le bas = désactivation de la balle
    if (position.y - RADIUS >= screenBounds.y) {
        isActive = false;
    }
}

sf::Vector2f Balle::normalize(const sf::Vector2f& vector) const {
    float length = std::sqrt(vector.x * vector.x + vector.y * vector.y);
    if (length == 0.0f) {
        return sf::Vector2f(0.0f, 0.0f);
    }
    return sf::Vector2f(vector.x / length, vector.y / length);
}