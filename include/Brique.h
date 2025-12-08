#pragma once

#include "GameObject.h"
#include <SFML/Graphics.hpp>

/**
 * @brief Énumération des types de briques
 */
enum class BriqueType {
    NORMALE,        // Brique standard
    RESISTANT,      // Plus de PV, plus difficile à détruire
    FRAGILE,        // Moins de PV, se détruit facilement
    INDESTRUCTIBLE, // Ne peut pas être détruite
    EXPLOSIVE,      // Explose et détruit les briques voisines
    BONUS          // Donne des bonus quand détruite
};

/**
 * @brief Classe représentant une brique destructible avec types variés
 * 
 * Les briques :
 * - Ont des points de vie variables selon le type
 * - Changent de couleur selon leur état
 * - Ont des effets spéciaux selon le type
 * - Peuvent donner des bonus
 */
class Brique : public GameObject {
private:
    int pointsDeVie;           // Points de vie de la brique
    int pointsDeVieMax;        // Points de vie maximum
    BriqueType type;           // Type de la brique
    bool isDetruite;           // La brique est-elle détruite ?
    float animationTimer;      // Timer pour animations
    sf::Color originalColor;   // Couleur d'origine
    
    // Couleurs selon les types et états
    static const sf::Color COULEUR_NORMALE_3PV;     // Normal 3 PV
    static const sf::Color COULEUR_NORMALE_2PV;     // Normal 2 PV
    static const sf::Color COULEUR_NORMALE_1PV;     // Normal 1 PV
    static const sf::Color COULEUR_RESISTANT;       // Résistant
    static const sf::Color COULEUR_FRAGILE;         // Fragile
    static const sf::Color COULEUR_INDESTRUCTIBLE;  // Indestructible
    static const sf::Color COULEUR_EXPLOSIVE;       // Explosive
    static const sf::Color COULEUR_BONUS;           // Bonus
    
    static constexpr float LARGEUR_BRIQUE = 60.0f;   // Largeur d'une brique
    static constexpr float HAUTEUR_BRIQUE = 25.0f;   // Hauteur d'une brique

public:
    /**
     * @brief Constructeur de la brique
     * @param pos Position de la brique
     * @param briqueType Type de la brique
     * @param pv Points de vie initiaux (optionnel, calculé selon le type si 0)
     */
    Brique(const sf::Vector2f& pos, BriqueType briqueType = BriqueType::NORMALE, int pv = 0);

    /**
     * @brief Met à jour la brique (animations, effets)
     * @param deltaTime Temps écoulé
     */
    void update(float deltaTime) override;

    /**
     * @brief Dessine la brique avec effets visuels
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
     * @brief Obtient le type de la brique
     * @return Type de la brique
     */
    BriqueType getType() const { return type; }

    /**
     * @brief Force la destruction de la brique
     */
    void detruire();

    /**
     * @brief Obtient les dimensions standard d'une brique
     * @return Vecteur (largeur, hauteur)
     */
    static sf::Vector2f getDimensions() { 
        return sf::Vector2f(LARGEUR_BRIQUE, HAUTEUR_BRIQUE); 
    }

    /**
     * @brief Calcule les points de vie par défaut pour un type
     * @param briqueType Type de brique
     * @return Points de vie recommandés
     */
    static int getDefaultPV(BriqueType briqueType);

    /**
     * @brief Vérifie si une brique peut être détruite
     * @return true si destructible
     */
    bool isDestructible() const;

private:
    /**
     * @brief Met à jour la couleur selon les points de vie et le type
     */
    void updateColor();

    /**
     * @brief Met à jour les animations
     * @param deltaTime Temps écoulé
     */
    void updateAnimation(float deltaTime);

    /**
     * @brief Dessine les effets visuels spéciaux
     * @param window Fenêtre de rendu
     */
    void drawEffects(sf::RenderWindow& window) const;
};