#include "SystemeParticules.h"
#include <cmath>
#include <random>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Particule::Particule(const sf::Vector2f& pos, const sf::Vector2f& vel, 
                    const sf::Color& col, float life, float sz)
    : position(pos), velocity(vel), color(col), lifetime(life), maxLifetime(life), size(sz) {
}

void Particule::update(float deltaTime) {
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
    
    // Gravité légère
    velocity.y += 50.0f * deltaTime;
    
    // Réduction de la durée de vie
    lifetime -= deltaTime;
    
    // Fade out
    float alpha = lifetime / maxLifetime;
    color.a = static_cast<sf::Uint8>(255 * alpha);
}

void Particule::draw(sf::RenderWindow& window) const {
    sf::CircleShape particle(size);
    particle.setPosition(position.x - size, position.y - size);
    particle.setFillColor(color);
    window.draw(particle);
}

SystemeParticules::SystemeParticules() {
}

void SystemeParticules::ajouterExplosion(const sf::Vector2f& position, int count, const sf::Color& color) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> angleDis(0, 2 * M_PI);
    std::uniform_real_distribution<> speedDis(50.0f, 150.0f);
    std::uniform_real_distribution<> lifeDis(0.5f, 1.5f);
    std::uniform_real_distribution<> sizeDis(1.0f, 3.0f);
    
    for (int i = 0; i < count; ++i) {
        float angle = angleDis(gen);
        float speed = speedDis(gen);
        float life = lifeDis(gen);
        float size = sizeDis(gen);
        
        sf::Vector2f velocity;
        velocity.x = std::cos(angle) * speed;
        velocity.y = std::sin(angle) * speed;
        
        sf::Color particleColor = color;
        // Variation de couleur
        particleColor.r = std::min(255, static_cast<int>(particleColor.r * (0.8f + 0.4f * lifeDis(gen))));
        
        auto particule = std::make_unique<Particule>(position, velocity, particleColor, life, size);
        particules.push_back(std::move(particule));
    }
}

void SystemeParticules::ajouterEtincelles(const sf::Vector2f& position, const sf::Vector2f& direction, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> spreadDis(-0.5f, 0.5f);
    std::uniform_real_distribution<> speedDis(80.0f, 120.0f);
    std::uniform_real_distribution<> lifeDis(0.3f, 0.8f);
    
    for (int i = 0; i < count; ++i) {
        sf::Vector2f velocity = direction;
        velocity.x += spreadDis(gen);
        velocity.y += spreadDis(gen);
        
        // Normaliser et appliquer la vitesse
        float length = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
        if (length > 0) {
            velocity.x = (velocity.x / length) * speedDis(gen);
            velocity.y = (velocity.y / length) * speedDis(gen);
        }
        
        sf::Color sparkColor = sf::Color::White;
        if (i % 3 == 0) sparkColor = sf::Color::Yellow;
        else if (i % 3 == 1) sparkColor = sf::Color(255, 165, 0); // Orange
        
        auto particule = std::make_unique<Particule>(position, velocity, sparkColor, lifeDis(gen), 1.5f);
        particules.push_back(std::move(particule));
    }
}

void SystemeParticules::update(float deltaTime) {
    for (auto& particule : particules) {
        particule->update(deltaTime);
    }
    
    nettoyerParticulesMortes();
}

void SystemeParticules::draw(sf::RenderWindow& window) const {
    for (const auto& particule : particules) {
        if (particule->isAlive()) {
            particule->draw(window);
        }
    }
}

void SystemeParticules::nettoyerParticulesMortes() {
    particules.erase(
        std::remove_if(particules.begin(), particules.end(),
                      [](const std::unique_ptr<Particule>& p) {
                          return !p->isAlive();
                      }),
        particules.end()
    );
}