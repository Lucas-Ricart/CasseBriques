#include "GameObject.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GameObject::GameObject(const sf::Vector2f& pos, const sf::Vector2f& sz, 
                      ShapeType shapeType, const sf::Color& col)
    : position(pos), size(sz), velocity(0.0f, 0.0f), rotation(0.0f), color(col), currentShapeType(shapeType) {
    createShape(shapeType);
    updateBoundingBox();
}

void GameObject::createShape(ShapeType shapeType) {
    switch (shapeType) {
        case ShapeType::CIRCLE: {
            auto circle = std::make_unique<sf::CircleShape>(size.x / 2.0f);
            circle->setOrigin(size.x / 2.0f, size.x / 2.0f);
            shape = std::move(circle);
            break;
        }
        case ShapeType::RECTANGLE: {
            auto rectangle = std::make_unique<sf::RectangleShape>(size);
            rectangle->setOrigin(size.x / 2.0f, size.y / 2.0f);
            shape = std::move(rectangle);
            break;
        }
    }
    
    if (shape) {
        shape->setPosition(position);
        shape->setRotation(rotation);
        shape->setFillColor(color);
    }
}

void GameObject::update(float deltaTime) {
    // Mise à jour de la position selon la vitesse
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
    
    // Mise à jour de la forme
    if (shape) {
        shape->setPosition(position);
        shape->setRotation(rotation);
    }
    
    // Mise à jour de la bounding box
    updateBoundingBox();
}

void GameObject::draw(sf::RenderWindow& window) const {
    if (shape) {
        window.draw(*shape);
    }
}

bool GameObject::collidesWith(const GameObject& other) const {
    return boundingBox.intersects(other.boundingBox);
}

sf::FloatRect GameObject::getBoundingBox() const {
    return boundingBox;
}

void GameObject::updateBoundingBox() {
    // Création d'une AABB simple autour de la position
    boundingBox.left = position.x - size.x / 2.0f;
    boundingBox.top = position.y - size.y / 2.0f;
    boundingBox.width = size.x;
    boundingBox.height = size.y;
}

void GameObject::setPosition(const sf::Vector2f& pos) {
    position = pos;
    if (shape) {
        shape->setPosition(position);
    }
    updateBoundingBox();
}

void GameObject::setSize(const sf::Vector2f& sz) {
    size = sz;
    // Recréer la forme avec la nouvelle taille
    createShape(currentShapeType);
    updateBoundingBox();
}

void GameObject::setRotation(float rot) {
    rotation = rot;
    if (shape) {
        shape->setRotation(rotation);
    }
}

void GameObject::setColor(const sf::Color& col) {
    color = col;
    if (shape) {
        shape->setFillColor(color);
    }
}