#pragma once

#include "GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Classe représentant une balle dans le jeu
 * 
 * La balle :
 * - Rebondit sur les murs et les objets
 * - Détruit les briques lors des collisions
 * - Peut sortir de l'écran par le bas (perte)
 */
class Balle : public GameObject {
private:
    float speed;                // Vitesse de la balle
    bool isActive;              // La balle est-elle en jeu ?
    sf::Vector2f screenBounds;  // Limites de l'écran
    
    static constexpr float DEFAULT_SPEED = 300.0f;  // Vitesse par défaut
    static constexpr float RADIUS = 8.0f;           // Rayon de la balle

public:
    /**
     * @brief Constructeur de la balle
     * @param startPos Position de départ
     * @param direction Direction initiale (vecteur normalisé)
     * @param screenWidth Largeur de l'écran
     * @param screenHeight Hauteur de l'écran
     */
    Balle(const sf::Vector2f& startPos, const sf::Vector2f& direction, 
          float screenWidth, float screenHeight);

    /**
     * @brief Met à jour la balle
     * @param deltaTime Temps écoulé depuis la dernière frame
     */
    void update(float deltaTime) override;

    /**
     * @brief Vérifie si la balle est active
     * @return true si la balle est en jeu
     */
    bool getIsActive() const { return isActive; }

    /**
     * @brief Désactive la balle
     */
    void deactivate() { isActive = false; }

    /**
     * @brief Fait rebondir la balle horizontalement
     */
    void bounceHorizontal();

    /**
     * @brief Fait rebondir la balle verticalement
     */
    void bounceVertical();

    /**
     * @brief Fait rebondir la balle dans une direction spécifique
     * @param normal Normale de la surface de rebond
     */
    void bounce(const sf::Vector2f& normal);

    /**
     * @brief Modifie la vitesse de la balle
     * @param newSpeed Nouvelle vitesse
     */
    void setSpeed(float newSpeed);

    /**
     * @brief Obtient la vitesse actuelle
     * @return Vitesse en pixels/seconde
     */
    float getSpeed() const { return speed; }

private:
    /**
     * @brief Vérifie les collisions avec les murs
     */
    void checkWallCollisions();

    /**
     * @brief Normalise un vecteur
     * @param vector Vecteur à normaliser
     * @return Vecteur normalisé
     */
    sf::Vector2f normalize(const sf::Vector2f& vector) const;
};