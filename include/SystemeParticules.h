#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

/**
 * @brief Classe pour une particule individuelle
 */
class Particule {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float size;
    
    Particule(const sf::Vector2f& pos, const sf::Vector2f& vel, 
              const sf::Color& col, float life, float sz = 2.0f);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    bool isAlive() const { return lifetime > 0.0f; }
};

/**
 * @brief Système de particules pour effets visuels
 */
class SystemeParticules {
private:
    std::vector<std::unique_ptr<Particule>> particules;
    
public:
    SystemeParticules();
    
    /**
     * @brief Ajoute des particules d'explosion
     * @param position Position de l'explosion
     * @param count Nombre de particules
     * @param color Couleur des particules
     */
    void ajouterExplosion(const sf::Vector2f& position, int count = 10, 
                         const sf::Color& color = sf::Color::Yellow);
    
    /**
     * @brief Ajoute des particules d'étincelles
     * @param position Position des étincelles
     * @param direction Direction principale
     * @param count Nombre de particules
     */
    void ajouterEtincelles(const sf::Vector2f& position, const sf::Vector2f& direction, 
                          int count = 5);
    
    /**
     * @brief Met à jour toutes les particules
     * @param deltaTime Temps écoulé
     */
    void update(float deltaTime);
    
    /**
     * @brief Dessine toutes les particules
     * @param window Fenêtre de rendu
     */
    void draw(sf::RenderWindow& window) const;
    
    /**
     * @brief Nettoie les particules mortes
     */
    void nettoyerParticulesMortes();
    
    /**
     * @brief Obtient le nombre de particules actives
     * @return Nombre de particules
     */
    size_t getNombreParticules() const { return particules.size(); }
};