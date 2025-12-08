#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include "GameObject.h"
#include "InputManager.h"
#include "Canon.h"
#include "Brique.h"
#include "NiveauManager.h"
#include "SystemeParticules.h"
#include "AssetManager.h"

/**
 * @brief Classe principale du jeu Casse-Briques
 */
class Game {
private:
    // Fenêtre SFML
    sf::RenderWindow window;
    sf::Event event;
    
    // Managers
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<NiveauManager> niveauManager;
    std::unique_ptr<SystemeParticules> systemeParticules;
    AssetManager& assetManager;
    
    // Objets de jeu
    std::unique_ptr<Canon> canon;
    std::vector<std::unique_ptr<Brique>> briques;
    std::vector<GameObject> munitions;
    
    // État du jeu
    enum class EtatJeu {
        Menu,
        EnJeu,
        Pause,
        GameOver,
        Victoire,
        Instructions
    };
    
    EtatJeu etatActuel;
    int score;
    int vies;
    int niveauActuel;
    float tempsJeu;
    
    // Interface utilisateur
    sf::Text textScore;
    sf::Text textVies;
    sf::Text textNiveau;
    sf::Text textInstructions;
    sf::RectangleShape barreVie;
    sf::RectangleShape fondBarreVie;
    
    // Configuration
    static constexpr float LARGEUR_FENETRE = 1024.0f;
    static constexpr float HAUTEUR_FENETRE = 768.0f;
    static constexpr int VIES_INITIALES = 3;
    static constexpr float VITESSE_MUNITION = 400.0f;

public:
    /**
     * @brief Constructeur de la classe Game
     */
    Game();

    /**
     * @brief Destructeur
     */
    ~Game();

    /**
     * @brief Initialise le jeu
     * @return true si l'initialisation a réussi
     */
    bool initialiser();

    /**
     * @brief Boucle principale du jeu
     */
    void executer();

    /**
     * @brief Gère les événements d'entrée
     */
    void gererEvenements();

    /**
     * @brief Met à jour la logique du jeu
     * @param deltaTime Temps écoulé depuis la dernière frame
     */
    void mettreAJour(float deltaTime);

    /**
     * @brief Affiche tous les éléments du jeu
     */
    void afficher();

private:
    /**
     * @brief Initialise l'interface utilisateur
     */
    void initialiserUI();

    /**
     * @brief Met à jour le menu principal
     * @param deltaTime Temps écoulé
     */
    void mettreAJourMenu(float deltaTime);

    /**
     * @brief Met à jour la logique de jeu
     * @param deltaTime Temps écoulé
     */
    void mettreAJourJeu(float deltaTime);

    /**
     * @brief Gère les collisions entre objets
     */
    void gererCollisions();

    /**
     * @brief Gère les collisions munition-brique
     * @param munition Référence vers la munition
     */
    void gererCollisionMunitionBrique(GameObject& munition);

    /**
     * @brief Traite la destruction d'une brique
     * @param indiceBrique Index de la brique dans le vecteur
     * @param positionImpact Position de l'impact
     */
    void traiterDestructionBrique(size_t indiceBrique, sf::Vector2f positionImpact);

    /**
     * @brief Ajoute des points au score
     * @param points Points à ajouter
     */
    void ajouterScore(int points);

    /**
     * @brief Retire une vie au joueur
     */
    void perdreVie();

    /**
     * @brief Vérifie si le niveau est terminé
     * @return true si toutes les briques destructibles sont détruites
     */
    bool niveauTermine() const;

    /**
     * @brief Passe au niveau suivant
     */
    void niveauSuivant();

    /**
     * @brief Réinitialise le niveau actuel
     */
    void reinitialiserNiveau();

    /**
     * @brief Démarre un nouveau jeu
     */
    void nouveauJeu();

    /**
     * @brief Affiche le menu principal
     */
    void afficherMenu();

    /**
     * @brief Affiche l'état de jeu
     */
    void afficherJeu();

    /**
     * @brief Affiche l'interface utilisateur
     */
    void afficherUI();

    /**
     * @brief Affiche les instructions
     */
    void afficherInstructions();

    /**
     * @brief Affiche l'écran de game over
     */
    void afficherGameOver();

    /**
     * @brief Nettoie les munitions sorties de l'écran
     */
    void nettoyerMunitions();

    /**
     * @brief Crée une munition depuis le canon
     * @param direction Direction de tir
     */
    void creerMunition(sf::Vector2f direction);

    /**
     * @brief Configure les callbacks d'entrée
     */
    void configurerCallbacks();

    /**
     * @brief Centre un texte horizontalement
     * @param text Texte à centrer
     * @param y Position Y
     */
    void centrerTexte(sf::Text& text, float y);
};