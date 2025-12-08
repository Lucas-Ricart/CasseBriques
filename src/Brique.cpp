#include "Brique.h"
#include <algorithm>

// Définition des couleurs statiques
const sf::Color Brique::COULEUR_3_PV = sf::Color::Red;
const sf::Color Brique::COULEUR_2_PV = sf::Color(255, 165, 0); // Orange
const sf::Color Brique::COULEUR_1_PV = sf::Color::Yellow;

Brique::Brique(const sf::Vector2f& pos, int pv)
    : GameObject(pos, sf::Vector2f(LARGEUR_BRIQUE, HAUTEUR_BRIQUE), 
                 ShapeType::RECTANGLE, sf::Color::Red),
      pointsDeVie(pv), pointsDeVieMax(pv), isDetruite(false) {
    
    // S'assurer que les points de vie sont dans la plage valide
    pointsDeVie = std::max(1, std::min(3, pointsDeVie));
    pointsDeVieMax = pointsDeVie;
    
    updateColor();
}

void Brique::update(float deltaTime) {
    // Les briques sont statiques, pas besoin de mise à jour de position
    // On peut ajouter des effets visuels ici si nécessaire
    GameObject::update(deltaTime);
}

void Brique::draw(sf::RenderWindow& window) const {
    // Ne dessiner que si la brique n'est pas détruite
    if (!isDetruite) {
        GameObject::draw(window);
    }
}

bool Brique::hit(int degats) {
    if (isDetruite) return true;
    
    pointsDeVie -= degats;
    
    if (pointsDeVie <= 0) {
        pointsDeVie = 0;
        isDetruite = true;
        return true;
    }
    
    // Mettre à jour la couleur selon les nouveaux points de vie
    updateColor();
    return false;
}

void Brique::updateColor() {
    sf::Color newColor;
    
    switch (pointsDeVie) {
        case 3:
            newColor = COULEUR_3_PV;
            break;
        case 2:
            newColor = COULEUR_2_PV;
            break;
        case 1:
            newColor = COULEUR_1_PV;
            break;
        default:
            newColor = sf::Color::Transparent; // Brique détruite
            break;
    }
    
    setColor(newColor);
}