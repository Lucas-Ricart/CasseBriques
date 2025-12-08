#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

/**
 * @brief Classe de base pour tous les objets du jeu
 * 
 * Cette classe représente un objet générique dans le jeu avec :
 * - Position et taille
 * - Vitesse et rotation
 * - Système de rendu (cercle ou rectangle)
 * - Détection de collisions AABB
 */
class GameObject {
protected:
    sf::Vector2f position;      // Position (x, y)
    sf::Vector2f size;          // Taille (largeur, hauteur)
    sf::Vector2f velocity;      // Vitesse de déplacement
    float rotation;             // Rotation en degrés
    sf::Color color;            // Couleur de l'objet
    ShapeType currentShapeType; // Type de forme actuel
    
    std::unique_ptr<sf::Shape> shape;  // Forme géométrique (cercle ou rectangle)
    sf::FloatRect boundingBox;         // Boîte englobante pour les collisions

public:
    enum class ShapeType {
        CIRCLE,
        RECTANGLE
    };

    /**
     * @brief Constructeur du GameObject
     * @param pos Position initiale
     * @param sz Taille de l'objet
     * @param shapeType Type de forme (cercle ou rectangle)
     * @param col Couleur de l'objet
     */
    GameObject(const sf::Vector2f& pos, const sf::Vector2f& sz, 
               ShapeType shapeType, const sf::Color& col = sf::Color::White);
    
    virtual ~GameObject() = default;

    // Méthodes principales
    virtual void update(float deltaTime);
    virtual void draw(sf::RenderWindow& window) const;

    // Gestion des collisions
    bool collidesWith(const GameObject& other) const;
    sf::FloatRect getBoundingBox() const;
    void updateBoundingBox();

    // Getters et Setters
    sf::Vector2f getPosition() const { return position; }
    void setPosition(const sf::Vector2f& pos);
    
    sf::Vector2f getSize() const { return size; }
    void setSize(const sf::Vector2f& sz);
    
    sf::Vector2f getVelocity() const { return velocity; }
    void setVelocity(const sf::Vector2f& vel) { velocity = vel; }
    
    float getRotation() const { return rotation; }
    void setRotation(float rot);
    
    sf::Color getColor() const { return color; }
    void setColor(const sf::Color& col);

protected:
    void createShape(ShapeType shapeType);
};