#include "Entities/Ball.h"
#include <cmath>
#include <algorithm>

Ball::Ball(const sf::Vector2f& pos, float screenW, float screenH)
    : GameObject(pos, sf::Vector2f(14, 14), ShapeType::Circle),
      speed(350.0f), baseSpeed(350.0f), screenBounds(screenW, screenH), 
      launched(false), noContactTimer(0.0f), speedBoosted(false) {
    
    setColor(sf::Color::Yellow);
    setOutlineColor(sf::Color::White);
    setOutlineThickness(1.0f);
}

void Ball::launch(const sf::Vector2f& direction) {
    sf::Vector2f dir = normalize(direction);
    setVelocity(dir * speed);
    launched = true;
    noContactTimer = 0.0f;
}

void Ball::reset(const sf::Vector2f& pos) {
    setPosition(pos);
    setVelocity(sf::Vector2f(0, 0));
    launched = false;
    noContactTimer = 0.0f;
    speedBoosted = false;
    speed = baseSpeed;
    setActive(true);
}

void Ball::bounceHorizontal() {
    sf::Vector2f vel = getVelocity();
    setVelocity(sf::Vector2f(-vel.x, vel.y));
    resetContactTimer();
}

void Ball::bounceVertical() {
    sf::Vector2f vel = getVelocity();
    setVelocity(sf::Vector2f(vel.x, -vel.y));
    resetContactTimer();
}

void Ball::bounce(const sf::Vector2f& normal) {
    sf::Vector2f vel = getVelocity();
    sf::Vector2f n = normalize(normal);
    
    float dot = vel.x * n.x + vel.y * n.y;
    
    // Ne rebondir que si on va vers l'obstacle
    if (dot > 0) return;
    
    sf::Vector2f newVel = vel - 2.0f * dot * n;
    
    // Conserver la vitesse
    float currentSpeed = std::sqrt(vel.x * vel.x + vel.y * vel.y);
    newVel = normalize(newVel) * currentSpeed;
    
    setVelocity(newVel);
    resetContactTimer();
}

void Ball::bounceOffPaddle(const sf::Vector2f& paddlePos, float paddleWidth) {
    // Calculer où la balle a touché (-1 = gauche, 1 = droite)
    float relativeIntersectX = (getPosition().x - paddlePos.x) / (paddleWidth / 2.0f);
    relativeIntersectX = std::max(-0.9f, std::min(0.9f, relativeIntersectX));
    
    // Angle de rebond (max 70 degrés)
    float bounceAngle = relativeIntersectX * (3.14159f / 2.5f);
    
    sf::Vector2f newVel;
    newVel.x = std::sin(bounceAngle) * speed;
    newVel.y = -std::abs(std::cos(bounceAngle)) * speed;
    
    setVelocity(newVel);
    resetContactTimer();
}

void Ball::bounceOffBrick(const sf::Vector2f& normal) {
    // Rebond classique sur la normale
    sf::Vector2f v = velocity;
    float dot = v.x * normal.x + v.y * normal.y;
    v = v - 2.f * dot * normal;

    // ⚡ Empêcher les rebonds quasi verticaux
    const float minHorizontalSpeed = 150.f; // Ajuste selon ton gameplay
    if (std::abs(v.x) < minHorizontalSpeed) {
        // Ajouter un petit décalage aléatoire pour éviter blocage
        float sign = (rand() % 2 == 0) ? 1.f : -1.f;
        v.x = sign * minHorizontalSpeed;
    }

    // Normaliser pour conserver la vitesse de la balle
    float speed = std::sqrt(v.x * v.x + v.y * v.y);
    v = (v / speed) * this->speed;

    this->velocity = v;
}

void Ball::update(float dt) {
    if (!launched) return;
    
    GameObject::update(dt);
    checkWallCollisions();
    updateNoContactTimer(dt);
}

void Ball::updateNoContactTimer(float dt) {
    noContactTimer += dt;
    
    // Si pas de contact depuis 8 secondes, accélérer
    if (noContactTimer >= NO_CONTACT_THRESHOLD && !speedBoosted) {
        speedBoosted = true;
        speed = baseSpeed * SPEED_BOOST;
        
        // Appliquer la nouvelle vitesse
        sf::Vector2f vel = getVelocity();
        vel = normalize(vel) * speed;
        setVelocity(vel);
    }
}

void Ball::resetContactTimer() {
    noContactTimer = 0.0f;
    
    // Réinitialiser la vitesse si elle était boostée
    if (speedBoosted) {
        speedBoosted = false;
        speed = baseSpeed;
        
        // Réappliquer la vitesse normale
        sf::Vector2f vel = getVelocity();
        vel = normalize(vel) * speed;
        setVelocity(vel);
    }
}

void Ball::setSpeed(float newSpeed) {
    baseSpeed = newSpeed;
    speed = newSpeed;
    
    // Réappliquer la vitesse
    if (launched) {
        sf::Vector2f vel = getVelocity();
        vel = normalize(vel) * speed;
        setVelocity(vel);
    }
}

void Ball::checkWallCollisions() {
    sf::Vector2f pos = getPosition();
    float radius = getSize().x / 2.0f;
    
    // Murs gauche/droit
    if (pos.x - radius <= 0) {
        setPosition(sf::Vector2f(radius + 1, pos.y));
        bounceHorizontal();
    } else if (pos.x + radius >= screenBounds.x) {
        setPosition(sf::Vector2f(screenBounds.x - radius - 1, pos.y));
        bounceHorizontal();
    }
    
    // Mur du haut
    if (pos.y - radius <= 0) {
        setPosition(sf::Vector2f(pos.x, radius + 1));
        bounceVertical();
    }
    
    // Sortie par le bas
    if (pos.y - radius > screenBounds.y) {
        setActive(false);
        launched = false;
    }
}

sf::Vector2f Ball::normalize(const sf::Vector2f& vec) {
    float len = std::sqrt(vec.x * vec.x + vec.y * vec.y);
    if (len == 0) return sf::Vector2f(0, -1);
    return vec / len;
}