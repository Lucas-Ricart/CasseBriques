#pragma once

#include "GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Classe représentant le canon du joueur avec fonctionnalités avancées
 * 
 * Le canon :
 * - Se trouve en bas de l'écran avec movement limité
 * - Suit la position de la souris (rotation)
 * - Peut tirer des balles avec différents types
 * - Gestion de munitions et cooldowns
 */
class Canon : public GameObject {
private:
    sf::Vector2f direction;      // Direction de visée
    bool canShoot;              // Peut-il tirer ?
    float shootCooldown;        // Temps de recharge
    int munitions;              // Nombre de munitions
    int munitionsMax;           // Munitions maximum
    float reloadTime;           // Temps de rechargement
    bool isReloading;           // En cours de rechargement
    
    // Configuration
    const float SHOOT_DELAY = 0.3f;     // Délai entre les tirs (secondes)
    const float RELOAD_TIME = 2.0f;     // Temps de rechargement total
    const int MUNITIONS_MAX = 5;        // Munitions maximum
    const float CANON_WIDTH = 80.0f;    // Largeur du canon
    const float CANON_HEIGHT = 25.0f;   // Hauteur du canon
    
    // Limites de mouvement
    float screenWidth;
    float screenHeight;
    float minX, maxX;           // Limites horizontales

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
     * @brief Dessine le canon avec informations HUD
     * @param window Fenêtre de rendu
     */
    void draw(sf::RenderWindow& window) const override;

    /**
     * @brief Fait pointer le canon vers une position
     * @param targetPosition Position cible (généralement la souris)
     */
    void aimAt(const sf::Vector2f& targetPosition);

    /**
     * @brief Déplace le canon horizontalement
     * @param deltaX Déplacement horizontal
     */
    void move(float deltaX);

    /**
     * @brief Vérifie si le canon peut tirer
     * @return true si le tir est possible
     */
    bool canShootBall() const { return canShoot && munitions > 0 && !isReloading; }

    /**
     * @brief Déclenche un tir (consomme munition, met en cooldown)
     * @return true si le tir a été effectué
     */
    bool shoot();

    /**
     * @brief Force le rechargement des munitions
     */
    void startReload();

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

    // Getters pour le HUD
    int getMunitions() const { return munitions; }
    int getMunitionsMax() const { return munitionsMax; }
    float getReloadProgress() const;
    bool getIsReloading() const { return isReloading; }
    float getCooldownProgress() const;

private:
    /**
     * @brief Calcule l'angle vers une position cible
     * @param target Position cible
     * @return Angle en radians
     */
    float calculateAngleToTarget(const sf::Vector2f& target) const;

    /**
     * @brief Dessine les informations HUD (munitions, rechargement)
     * @param window Fenêtre de rendu
     */
    void drawHUD(sf::RenderWindow& window) const;
};