// include/Managers/ParticleSystem.h
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

/**
 * @brief Classe représentant une particule individuelle
 */
class Particle {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float size;
    
    Particle(const sf::Vector2f& pos, const sf::Vector2f& vel,
             const sf::Color& col, float life, float sz = 3.0f);
    
    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    bool isAlive() const { return lifetime > 0.0f; }
};

/**
 * @brief Système de particules pour effets visuels
 */
class ParticleSystem {
private:
    std::vector<std::unique_ptr<Particle>> particles;

public:
    ParticleSystem();
    
    /**
     * @brief Ajoute une explosion de particules
     */
    void addExplosion(const sf::Vector2f& position, int count = 15,
                     const sf::Color& color = sf::Color::Yellow);
    
    /**
     * @brief Ajoute des étincelles directionnelles
     */
    void addSparks(const sf::Vector2f& position, const sf::Vector2f& direction,
                   int count = 8);
    
    /**
     * @brief Ajoute une traînée de particules
     */
    void addTrail(const sf::Vector2f& position, const sf::Color& color = sf::Color::White);
    
    /**
     * @brief Met à jour toutes les particules
     */
    void update(float dt);
    
    /**
     * @brief Dessine toutes les particules
     */
    void draw(sf::RenderWindow& window) const;
    
    /**
     * @brief Nettoie les particules mortes
     */
    void cleanup();
    
    /**
     * @brief Efface toutes les particules
     */
    void clear();
    
    size_t getParticleCount() const { return particles.size(); }
};