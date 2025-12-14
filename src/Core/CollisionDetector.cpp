#include "Core/CollisionDetector.h"
#include <cmath>
#include <algorithm>

bool CollisionDetector::checkAABB(const GameObject& obj1, const GameObject& obj2) {
    return obj1.getBoundingBox().intersects(obj2.getBoundingBox());
}

bool CollisionDetector::checkCircleCircle(const GameObject& obj1, const GameObject& obj2) {
    float dist = distance(obj1.getPosition(), obj2.getPosition());
    float radiusSum = obj1.getSize().x / 2.0f + obj2.getSize().x / 2.0f;
    return dist < radiusSum;
}

bool CollisionDetector::checkCircleRectangle(const GameObject& circle, const GameObject& rect) {
    sf::Vector2f circleCenter = circle.getPosition();
    float radius = circle.getSize().x / 2.0f;
    
    sf::Vector2f closestPoint = clampPoint(circleCenter, rect.getBoundingBox());
    float dist = distance(circleCenter, closestPoint);
    
    return dist < radius;
}

bool CollisionDetector::checkCollision(const GameObject& obj1, const GameObject& obj2) {
    if (!obj1.isActive() || !obj2.isActive()) return false;
    
    ShapeType type1 = obj1.getShapeType();
    ShapeType type2 = obj2.getShapeType();
    
    if (type1 == ShapeType::Circle && type2 == ShapeType::Circle) {
        return checkCircleCircle(obj1, obj2);
    } else if (type1 == ShapeType::Rectangle && type2 == ShapeType::Rectangle) {
        return checkAABB(obj1, obj2);
    } else if (type1 == ShapeType::Circle && type2 == ShapeType::Rectangle) {
        return checkCircleRectangle(obj1, obj2);
    } else {
        return checkCircleRectangle(obj2, obj1);
    }
}

sf::Vector2f CollisionDetector::getCollisionNormal(const GameObject& obj1, const GameObject& obj2) {
    sf::Vector2f normal = obj1.getPosition() - obj2.getPosition();
    return normalize(normal);
}

sf::Vector2f CollisionDetector::clampPoint(const sf::Vector2f& point, const sf::FloatRect& rect) {
    float x = std::max(rect.left, std::min(point.x, rect.left + rect.width));
    float y = std::max(rect.top, std::min(point.y, rect.top + rect.height));
    return sf::Vector2f(x, y);
}

float CollisionDetector::distance(const sf::Vector2f& p1, const sf::Vector2f& p2) {
    float dx = p1.x - p2.x;
    float dy = p1.y - p2.y;
    return std::sqrt(dx * dx + dy * dy);
}

sf::Vector2f CollisionDetector::normalize(const sf::Vector2f& vec) {
    float len = std::sqrt(vec.x * vec.x + vec.y * vec.y);
    if (len == 0) return sf::Vector2f(0, 0);
    return sf::Vector2f(vec.x / len, vec.y / len);
}