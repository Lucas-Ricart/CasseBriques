#include "Managers/ParticleSystem.h"
#include <cmath>
#include <random>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ===== Particle Implementation =====

Particle::Particle(const sf::Vector2f& pos, const sf::Vector2f& vel,
                   const sf::Color& col, float life, float sz)
    : position(pos), velocity(vel), color(col),
      lifetime(life), maxLifetime(life), size(sz) {
}

void Particle::update(float dt) {
    if (lifetime <= 0.0f) return;
    
    // Mise à jour position
    position += velocity * dt;
    
    // Gravité
    velocity.y += 300.0f * dt;
    
    // Friction
    velocity *= 0.98f;
    
    // Réduction durée de vie
    lifetime -= dt;
    
    // Fade out progressif
    float alpha = (lifetime / maxLifetime) * 255.0f;
    color.a = static_cast<sf::Uint8>(std::max(0.0f, alpha));
}

void Particle::draw(sf::RenderWindow& window) const {
    if (lifetime <= 0.0f) return;
    
    sf::CircleShape circle(size);
    circle.setPosition(position);
    circle.setFillColor(color);
    circle.setOrigin(size, size);
    
    window.draw(circle);
}

// ===== ParticleSystem Implementation =====

ParticleSystem::ParticleSystem() {
}

void ParticleSystem::addExplosion(const sf::Vector2f& position, int count,
                                 const sf::Color& color) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> angleDist(0.0, 2.0 * M_PI);
    std::uniform_real_distribution<> speedDist(50.0, 200.0);
    std::uniform_real_distribution<> lifeDist(0.3, 1.0);
    std::uniform_real_distribution<> sizeDist(2.0, 5.0);
    
    for (int i = 0; i < count; ++i) {
        float angle = static_cast<float>(angleDist(gen));
        float speed = static_cast<float>(speedDist(gen));
        float life = static_cast<float>(lifeDist(gen));
        float size = static_cast<float>(sizeDist(gen));
        
        sf::Vector2f velocity(
            std::cos(angle) * speed,
            std::sin(angle) * speed
        );
        
        auto particle = std::make_unique<Particle>(position, velocity, color, life, size);
        particles.push_back(std::move(particle));
    }
}

void ParticleSystem::addSparks(const sf::Vector2f& position,
                              const sf::Vector2f& direction, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> angleOffset(-0.5, 0.5);
    std::uniform_real_distribution<> speedDist(100.0, 250.0);
    std::uniform_real_distribution<> lifeDist(0.2, 0.6);
    
    // Couleurs variées pour les étincelles
    std::vector<sf::Color> colors = {
        sf::Color::Yellow,
        sf::Color::White,
        sf::Color(255, 165, 0), // Orange
        sf::Color(255, 200, 0)
    };
    
    // Calculer l'angle de base
    float baseAngle = std::atan2(direction.y, direction.x);
    
    for (int i = 0; i < count; ++i) {
        float offset = static_cast<float>(angleOffset(gen));
        float speed = static_cast<float>(speedDist(gen));
        float life = static_cast<float>(lifeDist(gen));
        float angle = baseAngle + offset;
        
        sf::Vector2f velocity(
            std::cos(angle) * speed,
            std::sin(angle) * speed
        );
        
        sf::Color color = colors[i % colors.size()];
        
        auto particle = std::make_unique<Particle>(position, velocity, color, life, 2.5f);
        particles.push_back(std::move(particle));
    }
}

void ParticleSystem::addTrail(const sf::Vector2f& position, const sf::Color& color) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> velDist(-20.0, 20.0);
    
    sf::Vector2f velocity(
        static_cast<float>(velDist(gen)),
        static_cast<float>(velDist(gen))
    );
    
    auto particle = std::make_unique<Particle>(position, velocity, color, 0.3f, 2.0f);
    particles.push_back(std::move(particle));
}

void ParticleSystem::update(float dt) {
    // Mettre à jour toutes les particules
    for (auto& particle : particles) {
        if (particle) {
            particle->update(dt);
        }
    }
    
    // Nettoyer les particules mortes
    cleanup();
}

void ParticleSystem::draw(sf::RenderWindow& window) const {
    for (const auto& particle : particles) {
        if (particle && particle->isAlive()) {
            particle->draw(window);
        }
    }
}

void ParticleSystem::cleanup() {
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const std::unique_ptr<Particle>& p) {
                return !p || !p->isAlive();
            }),
        particles.end()
    );
}

void ParticleSystem::clear() {
    particles.clear();
}