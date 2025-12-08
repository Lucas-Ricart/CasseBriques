#pragma once

#include "GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Classe représentant une brique destructible
 * 
 * Les briques :
 * - Ont des points de vie
 * - Changent de couleur selon leur état
 * - Peuvent être détruites
 */
class Brique : public GameObject {
private:
    int pointsDeVie;           // Points de vie de la brique
    int pointsDeVieMax;        // Points de vie maximum
    bool isDetruite;           // La brique est-elle détruite ?
    
    // Couleurs selon les points de vie
    static const sf::Color COULEUR_3_PV;    // 3 PV - Rouge
    static const sf::Color COULEUR_2_PV;    // 2 PV - Orange  
    static const sf::Color COULEUR_1_PV;    // 1 PV - Jaune
    
    static constexpr float LARGEUR_BRIQUE = 60.0f;   // Largeur d'une brique
    static constexpr float HAUTEUR_BRIQUE = 25.0f;   // Hauteur d'une brique

public:
    /**
     * @brief Constructeur de la brique
     * @param pos Position de la brique
     * @param pv Points de vie initiaux (1-3)
     */
    Brique(const sf::Vector2f& pos, int pv = 1);

    /**
     * @brief Met à jour la brique
     * @param deltaTime Temps écoulé (non utilisé pour les briques statiques)
     */
    void update(float deltaTime) override;

    /**
     * @brief Dessine la brique si elle n'est pas détruite
     * @param window Fenêtre de rendu
     */
    void draw(sf::RenderWindow& window) const override;

    /**
     * @brief La brique subit des dégâts
     * @param degats Nombre de points de dégâts (par défaut 1)
     * @return true si la brique est détruite
     */
    bool hit(int degats = 1);

    /**
     * @brief Vérifie si la brique est détruite
     * @return true si la brique est détruite
     */
    bool estDetruite() const { return isDetruite; }

    /**
     * @brief Obtient les points de vie actuels
     * @return Points de vie restants
     */
    int getPointsDeVie() const { return pointsDeVie; }

    /**
     * @brief Obtient les points de vie maximum
     * @return Points de vie maximum
     */
    int getPointsDeVieMax() const { return pointsDeVieMax; }

    /**
     * @brief Force la destruction de la brique
     */
    void detruire() { pointsDeVie = 0; isDetruite = true; }

    /**
     * @brief Obtient les dimensions standard d'une brique
     * @return Vecteur (largeur, hauteur)
     */
    static sf::Vector2f getDimensions() { 
        return sf::Vector2f(LARGEUR_BRIQUE, HAUTEUR_BRIQUE); 
    }

private:
    /**
     * @brief Met à jour la couleur selon les points de vie
     */
    void updateColor();
};