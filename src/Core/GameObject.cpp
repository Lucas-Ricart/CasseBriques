#include "Core/GameObject.h"

GameObject::GameObject(const sf::Vector2f& pos, const sf::Vector2f& sz, ShapeType type)
    : position(pos), velocity(0, 0), size(sz), rotation(0), 
      active(true), shapeType(type) {
    createShape();
    updateBoundingBox();
}

void GameObject::createShape() {
    if (shapeType == ShapeType::Circle) {
        float radius = size.x / 2.0f;
        auto circle = std::make_unique<sf::CircleShape>(radius);
        circle->setOrigin(radius, radius);
        shape = std::move(circle);
    } else {
        auto rect = std::make_unique<sf::RectangleShape>(size);
        rect->setOrigin(size.x / 2.0f, size.y / 2.0f);
        shape = std::move(rect);
    }
    
    if (shape) {
        shape->setPosition(position);
        shape->setRotation(rotation);
    }
}

void GameObject::update(float dt) {
    if (!active) return;
    
    position += velocity * dt;
    
    if (shape) {
        shape->setPosition(position);
        shape->setRotation(rotation);
    }
    
    updateBoundingBox();
}

void GameObject::draw(sf::RenderWindow& window) const {
    if (active && shape) {
        window.draw(*shape);
    }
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
    createShape(); // Recréer la forme avec la nouvelle taille
    updateBoundingBox();
}

void GameObject::setRotation(float angle) {
    rotation = angle;
    if (shape) {
        shape->setRotation(angle);
    }
}

void GameObject::setColor(const sf::Color& color) {
    if (shape) {
        shape->setFillColor(color);
    }
}

void GameObject::setOutlineColor(const sf::Color& color) {
    if (shape) {
        shape->setOutlineColor(color);
    }
}

void GameObject::setOutlineThickness(float thickness) {
    if (shape) {
        shape->setOutlineThickness(thickness);
    }
}

void GameObject::updateBoundingBox() {
    if (shapeType == ShapeType::Circle) {
        float radius = size.x / 2.0f;
        boundingBox.left = position.x - radius;
        boundingBox.top = position.y - radius;
        boundingBox.width = size.x;
        boundingBox.height = size.x;
    } else {
        boundingBox.left = position.x - size.x / 2.0f;
        boundingBox.top = position.y - size.y / 2.0f;
        boundingBox.width = size.x;
        boundingBox.height = size.y;
    }
}