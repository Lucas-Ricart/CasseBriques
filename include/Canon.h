#pragma once

#include "GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Classe représentant le canon du joueur
 * 
 * Le canon :
 * - Se trouve en bas de l'écran
 * - Suit la position de la souris (rotation)
 * - Peut tirer des balles
 */
class Canon : public GameObject {
private:
    sf::Vector2f direction;      // Direction de visée
    bool canShoot;              // Peut-il tirer ?
    float shootCooldown;        // Temps de recharge
    const float SHOOT_DELAY = 0.5f;  // Délai entre les tirs (secondes)

public:
    /**
     * @brief Constructeur du canon
     * @param screenWidth Largeur de l'écran pour centrer le canon
     * @param screenHeight Hauteur de l'écran pour positionner en bas
     */
    Canon(float screenWidth, float screenHeight);

    /**
     * @brief Met à jour le canon
     * @param deltaTime Temps écoulé depuis la dernière frame
     */
    void update(float deltaTime) override;

    /**
     * @brief Fait pointer le canon vers une position
     * @param targetPosition Position cible (généralement la souris)
     */
    void aimAt(const sf::Vector2f& targetPosition);

    /**
     * @brief Vérifie si le canon peut tirer
     * @return true si le tir est possible
     */
    bool canShootBall() const { return canShoot; }

    /**
     * @brief Déclenche un tir (met en cooldown)
     */
    void shoot();

    /**
     * @brief Obtient la direction de tir actuelle
     * @return Vecteur normalisé de la direction
     */
    sf::Vector2f getShootDirection() const { return direction; }

    /**
     * @brief Obtient la position de sortie de la balle
     * @return Position à l'extrémité du canon
     */
    sf::Vector2f getBulletSpawnPosition() const;

private:
    /**
     * @brief Calcule l'angle vers une position cible
     * @param target Position cible
     * @return Angle en radians
     */
    float calculateAngleToTarget(const sf::Vector2f& target) const;
};