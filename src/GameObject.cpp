#include "GameObject.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GameObject::GameObject(const sf::Vector2f& pos, const sf::Vector2f& sz, 
                      ShapeType shapeType, const sf::Color& col)
    : position(pos), size(sz), velocity(0.0f, 0.0f), rotation(0.0f), 
      color(col), currentShapeType(shapeType), isActive(true) {
    createShape(shapeType);
    updateBoundingBox();
}

void GameObject::createShape(ShapeType shapeType) {
    currentShapeType = shapeType;
    
    switch (shapeType) {
        case ShapeType::CIRCLE: {
            float radius = size.x / 2.0f;
            auto circle = std::make_unique<sf::CircleShape>(radius);
            circle->setOrigin(radius, radius);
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
    if (!isActive) return;
    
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
    if (shape && isActive) {
        window.draw(*shape);
    }
}

bool GameObject::collidesWith(const GameObject& other) const {
    if (!isActive || !other.isActive) return false;
    
    // Si les deux sont des rectangles, utiliser AABB simple
    if (currentShapeType == ShapeType::RECTANGLE && 
        other.currentShapeType == ShapeType::RECTANGLE) {
        return boundingBox.intersects(other.boundingBox);
    }
    
    // Si l'un est un cercle et l'autre un rectangle, utiliser la détection avancée
    if (currentShapeType == ShapeType::CIRCLE && 
        other.currentShapeType == ShapeType::RECTANGLE) {
        return circleRectangleCollision(*this, other);
    }
    
    if (currentShapeType == ShapeType::RECTANGLE && 
        other.currentShapeType == ShapeType::CIRCLE) {
        return circleRectangleCollision(other, *this);
    }
    
    // Si les deux sont des cercles, utiliser la distance entre centres
    if (currentShapeType == ShapeType::CIRCLE && 
        other.currentShapeType == ShapeType::CIRCLE) {
        float distance = std::sqrt(std::pow(position.x - other.position.x, 2) + 
                                  std::pow(position.y - other.position.y, 2));
        float combinedRadius = getRadius() + other.getRadius();
        return distance < combinedRadius;
    }
    
    return false;
}

bool GameObject::circleRectangleCollision(const GameObject& circle, const GameObject& rectangle) const {
    sf::Vector2f circleCenter = circle.getCenter();
    float radius = circle.getRadius();
    sf::FloatRect rect = rectangle.getBoundingBox();
    
    // Trouver le point le plus proche sur le rectangle par rapport au centre du cercle
    sf::Vector2f closestPoint = clampToRectangle(circleCenter, rect);
    
    // Calculer la distance entre le centre du cercle et ce point le plus proche
    float distance = std::sqrt(std::pow(circleCenter.x - closestPoint.x, 2) + 
                              std::pow(circleCenter.y - closestPoint.y, 2));
    
    return distance < radius;
}

sf::Vector2f GameObject::getCollisionNormal(const GameObject& other) const {
    sf::Vector2f normal(0.0f, 0.0f);
    
    if (currentShapeType == ShapeType::CIRCLE && 
        other.currentShapeType == ShapeType::RECTANGLE) {
        // Normal depuis le rectangle vers le cercle
        sf::Vector2f circleCenter = getCenter();
        sf::FloatRect rect = other.getBoundingBox();
        sf::Vector2f closestPoint = clampToRectangle(circleCenter, rect);
        
        normal.x = circleCenter.x - closestPoint.x;
        normal.y = circleCenter.y - closestPoint.y;
        
        // Normaliser
        float length = std::sqrt(normal.x * normal.x + normal.y * normal.y);
        if (length > 0.0f) {
            normal.x /= length;
            normal.y /= length;
        }
    } else {
        // Normal simple basé sur la position relative
        normal.x = position.x - other.position.x;
        normal.y = position.y - other.position.y;
        
        // Normaliser
        float length = std::sqrt(normal.x * normal.x + normal.y * normal.y);
        if (length > 0.0f) {
            normal.x /= length;
            normal.y /= length;
        }
    }
    
    return normal;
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

void GameObject::drawBoundingBox(sf::RenderWindow& window) const {
    if (!isActive) return;
    
    sf::RectangleShape debugRect;
    debugRect.setPosition(boundingBox.left, boundingBox.top);
    debugRect.setSize(sf::Vector2f(boundingBox.width, boundingBox.height));
    debugRect.setFillColor(sf::Color::Transparent);
    debugRect.setOutlineColor(sf::Color::Green);
    debugRect.setOutlineThickness(1.0f);
    
    window.draw(debugRect);
}

float GameObject::distancePointToRectangle(const sf::Vector2f& point, const sf::FloatRect& rect) const {
    sf::Vector2f closestPoint = clampToRectangle(point, rect);
    return std::sqrt(std::pow(point.x - closestPoint.x, 2) + std::pow(point.y - closestPoint.y, 2));
}

sf::Vector2f GameObject::clampToRectangle(const sf::Vector2f& point, const sf::FloatRect& rect) const {
    sf::Vector2f clamped;
    clamped.x = std::max(rect.left, std::min(point.x, rect.left + rect.width));
    clamped.y = std::max(rect.top, std::min(point.y, rect.top + rect.height));
    return clamped;
}