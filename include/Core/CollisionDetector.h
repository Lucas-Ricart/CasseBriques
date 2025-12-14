#pragma once

#include "Core/GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Utilitaire de détection de collisions
 */
class CollisionDetector {
public:
    // Collision AABB simple
    static bool checkAABB(const GameObject& obj1, const GameObject& obj2);
    
    // Collision cercle-cercle
    static bool checkCircleCircle(const GameObject& obj1, const GameObject& obj2);
    
    // Collision cercle-rectangle (avancée)
    static bool checkCircleRectangle(const GameObject& circle, const GameObject& rect);
    
    // Détection automatique selon les types
    static bool checkCollision(const GameObject& obj1, const GameObject& obj2);
    
    // Calcul de la normale de collision
    static sf::Vector2f getCollisionNormal(const GameObject& obj1, const GameObject& obj2);

private:
    static sf::Vector2f clampPoint(const sf::Vector2f& point, const sf::FloatRect& rect);
    static float distance(const sf::Vector2f& p1, const sf::Vector2f& p2);
    static sf::Vector2f normalize(const sf::Vector2f& vec);
};