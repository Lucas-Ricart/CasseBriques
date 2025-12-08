#include "Canon.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Canon::Canon(float screenWidth, float screenHeight) 
    : GameObject(sf::Vector2f(screenWidth / 2.0f, screenHeight - 60.0f), 
                 sf::Vector2f(CANON_WIDTH, CANON_HEIGHT), 
                 ShapeType::RECTANGLE, 
                 sf::Color::Blue),
      direction(0.0f, -1.0f), canShoot(true), shootCooldown(0.0f),
      munitions(MUNITIONS_MAX), munitionsMax(MUNITIONS_MAX), 
      reloadTime(0.0f), isReloading(false),
      screenWidth(screenWidth), screenHeight(screenHeight) {
    
    // Définir les limites de mouvement horizontal
    minX = CANON_WIDTH / 2.0f + 10.0f;
    maxX = screenWidth - CANON_WIDTH / 2.0f - 10.0f;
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
    
    // Gestion du rechargement
    if (isReloading) {
        reloadTime -= deltaTime;
        if (reloadTime <= 0.0f) {
            isReloading = false;
            munitions = munitionsMax;
            reloadTime = 0.0f;
        }
    }
    
    // Rechargement automatique si plus de munitions
    if (munitions <= 0 && !isReloading) {
        startReload();
    }
}

void Canon::draw(sf::RenderWindow& window) const {
    // Dessiner le canon
    GameObject::draw(window);
    
    // Dessiner le HUD
    drawHUD(window);
}

void Canon::aimAt(const sf::Vector2f& targetPosition) {
    float angle = calculateAngleToTarget(targetPosition);
    
    // Limiter l'angle de visée (ne peut pas tirer vers le bas)
    float angleDegrees = angle * 180.0f / M_PI;
    angleDegrees = std::max(-80.0f, std::min(80.0f, angleDegrees));
    
    setRotation(angleDegrees);
    
    // Calcul du vecteur direction normalisé
    float angleRad = angleDegrees * M_PI / 180.0f;
    direction.x = std::cos(angleRad);
    direction.y = std::sin(angleRad);
}

void Canon::move(float deltaX) {
    sf::Vector2f newPos = getPosition();
    newPos.x += deltaX;
    
    // Appliquer les limites
    newPos.x = std::max(minX, std::min(maxX, newPos.x));
    
    setPosition(newPos);
}

bool Canon::shoot() {
    if (canShootBall()) {
        canShoot = false;
        shootCooldown = SHOOT_DELAY;
        munitions--;
        return true;
    }
    return false;
}

void Canon::startReload() {
    if (!isReloading && munitions < munitionsMax) {
        isReloading = true;
        reloadTime = RELOAD_TIME;
    }
}

sf::Vector2f Canon::getBulletSpawnPosition() const {
    // Position à l'extrémité du canon dans sa direction de tir
    float canonLength = size.x / 2.0f + 5.0f; // Un peu en avant du canon
    sf::Vector2f spawnPos;
    spawnPos.x = position.x + direction.x * canonLength;
    spawnPos.y = position.y + direction.y * canonLength;
    return spawnPos;
}

float Canon::getReloadProgress() const {
    if (!isReloading) return 1.0f;
    return 1.0f - (reloadTime / RELOAD_TIME);
}

float Canon::getCooldownProgress() const {
    if (canShoot) return 1.0f;
    return 1.0f - (shootCooldown / SHOOT_DELAY);
}

float Canon::calculateAngleToTarget(const sf::Vector2f& target) const {
    sf::Vector2f diff = target - position;
    return std::atan2(diff.y, diff.x);
}

void Canon::drawHUD(sf::RenderWindow& window) const {
    const float hudX = 10.0f;
    const float hudY = 10.0f;
    
    // Barre de munitions
    sf::RectangleShape munitionBar;
    munitionBar.setSize(sf::Vector2f(200.0f, 20.0f));
    munitionBar.setPosition(hudX, hudY);
    munitionBar.setFillColor(sf::Color::Black);
    munitionBar.setOutlineColor(sf::Color::White);
    munitionBar.setOutlineThickness(2.0f);
    window.draw(munitionBar);
    
    // Remplissage munitions
    float munitionPercent = static_cast<float>(munitions) / static_cast<float>(munitionsMax);
    sf::RectangleShape munitionFill;
    munitionFill.setSize(sf::Vector2f(196.0f * munitionPercent, 16.0f));
    munitionFill.setPosition(hudX + 2.0f, hudY + 2.0f);
    munitionFill.setFillColor(munitions > 2 ? sf::Color::Green : 
                             munitions > 0 ? sf::Color::Yellow : sf::Color::Red);
    window.draw(munitionFill);
    
    // Barre de rechargement
    if (isReloading) {
        sf::RectangleShape reloadBar;
        reloadBar.setSize(sf::Vector2f(200.0f, 10.0f));
        reloadBar.setPosition(hudX, hudY + 30.0f);
        reloadBar.setFillColor(sf::Color::Black);
        reloadBar.setOutlineColor(sf::Color::Blue);
        reloadBar.setOutlineThickness(1.0f);
        window.draw(reloadBar);
        
        // Progrès rechargement
        sf::RectangleShape reloadFill;
        reloadFill.setSize(sf::Vector2f(198.0f * getReloadProgress(), 8.0f));
        reloadFill.setPosition(hudX + 1.0f, hudY + 31.0f);
        reloadFill.setFillColor(sf::Color::Cyan);
        window.draw(reloadFill);
    }
    
    // Indicateur de cooldown
    if (!canShoot && !isReloading) {
        sf::CircleShape cooldownIndicator(15.0f);
        cooldownIndicator.setPosition(hudX + 220.0f, hudY);
        cooldownIndicator.setFillColor(sf::Color::Red);
        cooldownIndicator.setOrigin(15.0f, 15.0f);
        
        // Animation rotation
        cooldownIndicator.setRotation(getCooldownProgress() * 360.0f);
        window.draw(cooldownIndicator);
    }
}