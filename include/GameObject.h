#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <cmath>

/**
 * @brief Classe de base pour tous les objets du jeu
 * 
 * Cette classe représente un objet générique dans le jeu avec :
 * - Position et taille
 * - Vitesse et rotation
 * - Système de rendu (cercle ou rectangle)
 * - Détection de collisions AABB et Circle-AABB avancée
 */
class GameObject {
protected:
    sf::Vector2f position;      // Position (x, y)
    sf::Vector2f size;          // Taille (largeur, hauteur)
    sf::Vector2f velocity;      // Vitesse de déplacement
    float rotation;             // Rotation en degrés
    sf::Color color;            // Couleur de l'objet
    ShapeType currentShapeType; // Type de forme actuel
    bool isActive;              // Objet actif ou non
    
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

    // Gestion des collisions avancées
    bool collidesWith(const GameObject& other) const;
    bool circleRectangleCollision(const GameObject& circle, const GameObject& rectangle) const;
    sf::Vector2f getCollisionNormal(const GameObject& other) const;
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
    
    ShapeType getShapeType() const { return currentShapeType; }
    
    bool getIsActive() const { return isActive; }
    void setActive(bool active) { isActive = active; }
    
    // Méthodes utilitaires
    float getRadius() const { return size.x / 2.0f; }
    sf::Vector2f getCenter() const { return position; }
    
    // Méthodes de débogage
    void drawBoundingBox(sf::RenderWindow& window) const;

protected:
    void createShape(ShapeType shapeType);
    
private:
    // Utilitaires pour collisions avancées
    float distancePointToRectangle(const sf::Vector2f& point, const sf::FloatRect& rect) const;
    sf::Vector2f clampToRectangle(const sf::Vector2f& point, const sf::FloatRect& rect) const;
};