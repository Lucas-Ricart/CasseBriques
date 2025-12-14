#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

enum class ShapeType {
    Circle,
    Rectangle
};

/**
 * @brief Classe de base pour tous les objets du jeu
 */
class GameObject {
protected:
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Vector2f size;
    float rotation;
    bool active;
    
    ShapeType shapeType;
    std::unique_ptr<sf::Shape> shape;
    sf::FloatRect boundingBox;

public:
    GameObject(const sf::Vector2f& pos, const sf::Vector2f& sz, ShapeType type);
    virtual ~GameObject() = default;

    // Méthodes virtuelles
    virtual void update(float dt);
    virtual void draw(sf::RenderWindow& window) const;

    // Getters/Setters
    const sf::Vector2f& getPosition() const { return position; }
    void setPosition(const sf::Vector2f& pos);
    
    const sf::Vector2f& getVelocity() const { return velocity; }
    void setVelocity(const sf::Vector2f& vel) { velocity = vel; }
    
    const sf::Vector2f& getSize() const { return size; }
    void setSize(const sf::Vector2f& sz);
    
    float getRotation() const { return rotation; }
    void setRotation(float angle);
    
    bool isActive() const { return active; }
    void setActive(bool state) { active = state; }
    
    ShapeType getShapeType() const { return shapeType; }
    const sf::FloatRect& getBoundingBox() const { return boundingBox; }
    
    // Apparence
    void setColor(const sf::Color& color);
    void setOutlineColor(const sf::Color& color);
    void setOutlineThickness(float thickness);

protected:
    void createShape();
    void updateBoundingBox();
};