#include "Brique.h"
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Définition des couleurs statiques
const sf::Color Brique::COULEUR_NORMALE_3PV = sf::Color::Red;
const sf::Color Brique::COULEUR_NORMALE_2PV = sf::Color(255, 165, 0); // Orange
const sf::Color Brique::COULEUR_NORMALE_1PV = sf::Color::Yellow;
const sf::Color Brique::COULEUR_RESISTANT = sf::Color(139, 69, 19);   // Marron
const sf::Color Brique::COULEUR_FRAGILE = sf::Color(173, 216, 230);   // Bleu clair
const sf::Color Brique::COULEUR_INDESTRUCTIBLE = sf::Color(105, 105, 105); // Gris foncé
const sf::Color Brique::COULEUR_EXPLOSIVE = sf::Color::Magenta;
const sf::Color Brique::COULEUR_BONUS = sf::Color::Green;

Brique::Brique(const sf::Vector2f& pos, BriqueType briqueType, int pv)
    : GameObject(pos, sf::Vector2f(LARGEUR_BRIQUE, HAUTEUR_BRIQUE), 
                 ShapeType::RECTANGLE, sf::Color::Red),
      type(briqueType), isDetruite(false), animationTimer(0.0f) {
    
    // Définir les PV selon le type si non spécifiés
    if (pv <= 0) {
        pointsDeVie = getDefaultPV(type);
    } else {
        pointsDeVie = pv;
    }
    
    pointsDeVieMax = pointsDeVie;
    
    updateColor();
    originalColor = getColor();
}

void Brique::update(float deltaTime) {
    if (isDetruite) return;
    
    // Appel de la méthode parent
    GameObject::update(deltaTime);
    
    // Mise à jour des animations
    updateAnimation(deltaTime);
}

void Brique::draw(sf::RenderWindow& window) const {
    // Ne dessiner que si la brique n'est pas détruite
    if (!isDetruite) {
        GameObject::draw(window);
        drawEffects(window);
    }
}

bool Brique::hit(int degats) {
    if (isDetruite || !isDestructible()) return false;
    
    pointsDeVie -= degats;
    
    if (pointsDeVie <= 0) {
        detruire();
        return true;
    }
    
    // Mettre à jour la couleur selon les nouveaux points de vie
    updateColor();
    
    // Animation de hit (flash blanc)
    setColor(sf::Color::White);
    animationTimer = 0.1f;
    
    return false;
}

void Brique::detruire() {
    if (type == BriqueType::INDESTRUCTIBLE) return;
    
    pointsDeVie = 0;
    isDetruite = true;
    setActive(false);
}

int Brique::getDefaultPV(BriqueType briqueType) {
    switch (briqueType) {
        case BriqueType::FRAGILE:
            return 1;
        case BriqueType::NORMALE:
        case BriqueType::BONUS:
            return 2;
        case BriqueType::RESISTANT:
            return 4;
        case BriqueType::EXPLOSIVE:
            return 1;
        case BriqueType::INDESTRUCTIBLE:
            return 999; // Pratiquement indestructible
        default:
            return 2;
    }
}

bool Brique::isDestructible() const {
    return type != BriqueType::INDESTRUCTIBLE;
}

void Brique::updateColor() {
    sf::Color newColor;
    
    switch (type) {
        case BriqueType::INDESTRUCTIBLE:
            newColor = COULEUR_INDESTRUCTIBLE;
            break;
        case BriqueType::FRAGILE:
            newColor = COULEUR_FRAGILE;
            break;
        case BriqueType::EXPLOSIVE:
            newColor = COULEUR_EXPLOSIVE;
            break;
        case BriqueType::BONUS:
            newColor = COULEUR_BONUS;
            break;
        case BriqueType::RESISTANT:
            newColor = COULEUR_RESISTANT;
            break;
        case BriqueType::NORMALE:
        default:
            switch (pointsDeVie) {
                case 1:
                    newColor = COULEUR_NORMALE_1PV;
                    break;
                case 2:
                    newColor = COULEUR_NORMALE_2PV;
                    break;
                case 3:
                default:
                    newColor = COULEUR_NORMALE_3PV;
                    break;
            }
            break;
    }
    
    setColor(newColor);
    originalColor = newColor;
}

void Brique::updateAnimation(float deltaTime) {
    if (animationTimer > 0.0f) {
        animationTimer -= deltaTime;
        
        if (animationTimer <= 0.0f) {
            // Restaurer la couleur d'origine
            setColor(originalColor);
            animationTimer = 0.0f;
        }
    }
    
    // Animation spéciale pour les briques explosives (pulsation)
    if (type == BriqueType::EXPLOSIVE && !isDetruite) {
        float pulse = std::sin(animationTimer * 10.0f) * 0.3f + 0.7f;
        sf::Color currentColor = originalColor;
        currentColor.r = static_cast<sf::Uint8>(currentColor.r * pulse);
        currentColor.g = static_cast<sf::Uint8>(currentColor.g * pulse);
        currentColor.b = static_cast<sf::Uint8>(currentColor.b * pulse);
        setColor(currentColor);
    }
    
    // Animation pour les briques bonus (rotation de couleur)
    if (type == BriqueType::BONUS && !isDetruite) {
        animationTimer += deltaTime * 2.0f;
        float hue = std::fmod(animationTimer, 2.0f * M_PI);
        sf::Uint8 red = static_cast<sf::Uint8>((std::sin(hue) + 1.0f) * 127.5f);
        sf::Uint8 green = static_cast<sf::Uint8>((std::sin(hue + 2.0f * M_PI / 3.0f) + 1.0f) * 127.5f);
        sf::Uint8 blue = static_cast<sf::Uint8>((std::sin(hue + 4.0f * M_PI / 3.0f) + 1.0f) * 127.5f);
        setColor(sf::Color(red, green, blue));
    }
}

void Brique::drawEffects(sf::RenderWindow& window) const {
    if (isDetruite) return;
    
    // Effet de bordure pour les briques spéciales
    if (type == BriqueType::INDESTRUCTIBLE || type == BriqueType::EXPLOSIVE) {
        sf::RectangleShape border;
        border.setSize(sf::Vector2f(LARGEUR_BRIQUE + 4, HAUTEUR_BRIQUE + 4));
        border.setPosition(getPosition().x - LARGEUR_BRIQUE/2 - 2, 
                          getPosition().y - HAUTEUR_BRIQUE/2 - 2);
        border.setFillColor(sf::Color::Transparent);
        
        if (type == BriqueType::INDESTRUCTIBLE) {
            border.setOutlineColor(sf::Color::White);
        } else if (type == BriqueType::EXPLOSIVE) {
            border.setOutlineColor(sf::Color::Red);
        }
        
        border.setOutlineThickness(2.0f);
        window.draw(border);
    }
    
    // Effet d'étincelles pour les briques bonus
    if (type == BriqueType::BONUS) {
        for (int i = 0; i < 3; ++i) {
            sf::CircleShape spark(2.0f);
            float angle = animationTimer + i * 2.0f * M_PI / 3.0f;
            float radius = 30.0f + std::sin(animationTimer * 3.0f) * 5.0f;
            
            spark.setPosition(
                getPosition().x + std::cos(angle) * radius,
                getPosition().y + std::sin(angle) * radius
            );
            spark.setFillColor(sf::Color::White);
            window.draw(spark);
        }
    }
}