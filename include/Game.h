#pragma once

#include "GameObject.h"
#include "InputManager.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

// Forward declarations
class Canon;
class Balle;
class Brique;

/**
 * @brief Classe principale du jeu Casse-Briques
 * 
 * Gère :
 * - La boucle de jeu principale
 * - L'initialisation des objets
 * - La logique de gameplay
 * - Le rendu
 */
class Game {
private:
    sf::RenderWindow window;
    InputManager inputManager;
    sf::Clock clock;
    
    // États du jeu
    bool isRunning;
    bool gameWon;
    bool gameLost;
    
    // Objets du jeu
    std::unique_ptr<Canon> canon;
    std::vector<std::unique_ptr<Balle>> balles;
    std::vector<std::vector<std::unique_ptr<Brique>>> grilleBriques;
    
    // Configuration de la grille
    static constexpr int LIGNES_BRIQUES = 8;
    static constexpr int COLONNES_BRIQUES = 12;
    static constexpr float ESPACEMENT_BRIQUES = 5.0f;
    
    // Configuration de l'écran
    static constexpr unsigned int LARGEUR_ECRAN = 800;
    static constexpr unsigned int HAUTEUR_ECRAN = 600;

public:
    /**
     * @brief Constructeur du jeu
     */
    Game();

    /**
     * @brief Destructeur du jeu
     */
    ~Game();

    /**
     * @brief Lance la boucle de jeu principale
     */
    void run();

private:
    // Méthodes d'initialisation
    void initializeGame();
    void initializeCanon();
    void initializeBriques();
    void setupInputCallbacks();

    // Boucle de jeu
    void handleEvents();
    void update(float deltaTime);
    void render();

    // Logique de jeu
    void updateBalles(float deltaTime);
    void checkCollisions();
    void checkGameState();
    void removeDestroyedObjects();

    // Callbacks d'entrée
    void onMouseClick(const sf::Vector2f& mousePos);
    void onMouseMove();
    
    // Utilitaires
    bool areAllBriquesDetruites() const;
    void resetGame();
};