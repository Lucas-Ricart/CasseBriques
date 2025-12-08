#include "Game.h"
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Game::Game() 
    : window(sf::VideoMode(static_cast<unsigned int>(LARGEUR_FENETRE), 
                          static_cast<unsigned int>(HAUTEUR_FENETRE)), 
             "Casse-Briques SFML", sf::Style::Close)
    , assetManager(AssetManager::getInstance())
    , etatActuel(EtatJeu::Menu)
    , score(0)
    , vies(VIES_INITIALES)
    , niveauActuel(1)
    , tempsJeu(0.0f) {
    
    window.setFramerateLimit(60);
}

Game::~Game() = default;

bool Game::initialiser() {
    std::cout << "Initialisation du jeu..." << std::endl;
    
    // Charger les ressources
    if (!assetManager.chargerRessourcesDefaut()) {
        std::cerr << "Erreur lors du chargement des ressources" << std::endl;
    }
    
    // Initialiser les managers
    inputManager = std::make_unique<InputManager>();
    niveauManager = std::make_unique<NiveauManager>();
    systemeParticules = std::make_unique<SystemeParticules>();
    
    // Créer le canon
    canon = std::make_unique<Canon>(sf::Vector2f(LARGEUR_FENETRE / 2, HAUTEUR_FENETRE - 50));
    
    // Configurer les callbacks d'entrée
    configurerCallbacks();
    
    // Initialiser l'interface utilisateur
    initialiserUI();
    
    std::cout << "Jeu initialisé avec succès!" << std::endl;
    return true;
}

void Game::configurerCallbacks() {
    // Callbacks pour le menu
    inputManager->ajouterCallbackKeyPressed(sf::Keyboard::Enter, [this]() {
        if (etatActuel == EtatJeu::Menu) {
            nouveauJeu();
        } else if (etatActuel == EtatJeu::GameOver || etatActuel == EtatJeu::Victoire) {
            etatActuel = EtatJeu::Menu;
        }
    });
    
    inputManager->ajouterCallbackKeyPressed(sf::Keyboard::I, [this]() {
        if (etatActuel == EtatJeu::Menu) {
            etatActuel = EtatJeu::Instructions;
        }
    });
    
    inputManager->ajouterCallbackKeyPressed(sf::Keyboard::Escape, [this]() {
        if (etatActuel == EtatJeu::Instructions) {
            etatActuel = EtatJeu::Menu;
        } else if (etatActuel == EtatJeu::EnJeu) {
            etatActuel = EtatJeu::Pause;
        } else if (etatActuel == EtatJeu::Pause) {
            etatActuel = EtatJeu::EnJeu;
        }
    });
    
    // Callbacks pour le jeu
    inputManager->ajouterCallbackKeyPressed(sf::Keyboard::Space, [this]() {
        if (etatActuel == EtatJeu::EnJeu && canon) {
            sf::Vector2f direction = canon->getDirection();
            creerMunition(direction);
        }
    });
    
    inputManager->ajouterCallbackKeyPressed(sf::Keyboard::R, [this]() {
        if (etatActuel == EtatJeu::EnJeu) {
            reinitialiserNiveau();
        }
    });
}

void Game::initialiserUI() {
    sf::Font* police = assetManager.getFont("default");
    
    if (police) {
        textScore.setFont(*police);
        textVies.setFont(*police);
        textNiveau.setFont(*police);
        textInstructions.setFont(*police);
        
        textScore.setCharacterSize(24);
        textVies.setCharacterSize(24);
        textNiveau.setCharacterSize(24);
        textInstructions.setCharacterSize(36);
        
        textScore.setFillColor(sf::Color::White);
        textVies.setFillColor(sf::Color::White);
        textNiveau.setFillColor(sf::Color::White);
        textInstructions.setFillColor(sf::Color::Yellow);
    }
    
    // Barre de vie
    fondBarreVie.setSize(sf::Vector2f(200, 20));
    fondBarreVie.setPosition(10, 40);
    fondBarreVie.setFillColor(sf::Color::Red);
    fondBarreVie.setOutlineThickness(2);
    fondBarreVie.setOutlineColor(sf::Color::White);
    
    barreVie.setSize(sf::Vector2f(200, 20));
    barreVie.setPosition(10, 40);
    barreVie.setFillColor(sf::Color::Green);
}

void Game::executer() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        gererEvenements();
        mettreAJour(deltaTime);
        afficher();
    }
}

void Game::gererEvenements() {
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (inputManager) {
            inputManager->gererEvenement(event);
        }
    }
    
    if (inputManager) {
        inputManager->mettreAJour();
    }
}

void Game::mettreAJour(float deltaTime) {
    tempsJeu += deltaTime;
    
    switch (etatActuel) {
        case EtatJeu::Menu:
            mettreAJourMenu(deltaTime);
            break;
            
        case EtatJeu::EnJeu:
            mettreAJourJeu(deltaTime);
            break;
            
        case EtatJeu::Pause:
            // Pas de mise à jour en pause
            break;
            
        case EtatJeu::GameOver:
        case EtatJeu::Victoire:
        case EtatJeu::Instructions:
            // Mise à jour minimale pour les effets visuels
            if (systemeParticules) {
                systemeParticules->mettreAJour(deltaTime);
            }
            break;
    }
}

void Game::mettreAJourMenu(float deltaTime) {
    if (systemeParticules) {
        systemeParticules->mettreAJour(deltaTime);
        
        // Ajouter quelques particules décoratives
        static float tempsDernierEffet = 0;
        tempsDernierEffet += deltaTime;
        if (tempsDernierEffet > 2.0f) {
            systemeParticules->ajouterEtincelles(
                sf::Vector2f(rand() % (int)LARGEUR_FENETRE, rand() % (int)HAUTEUR_FENETRE),
                sf::Color::Yellow
            );
            tempsDernierEffet = 0;
        }
    }
}

void Game::mettreAJourJeu(float deltaTime) {
    // Mettre à jour le canon
    if (canon) {
        // Viser vers la souris
        sf::Vector2i positionSouris = sf::Mouse::getPosition(window);
        sf::Vector2f positionSourisF(static_cast<float>(positionSouris.x), static_cast<float>(positionSouris.y));
        canon->viserVers(positionSourisF);
        canon->mettreAJour(deltaTime);
    }
    
    // Mettre à jour les munitions
    for (auto& munition : munitions) {
        munition.mettreAJour(deltaTime);
    }
    
    // Mettre à jour les briques
    for (auto& brique : briques) {
        if (brique) {
            brique->mettreAJour(deltaTime);
        }
    }
    
    // Mettre à jour le système de particules
    if (systemeParticules) {
        systemeParticules->mettreAJour(deltaTime);
    }
    
    // Gérer les collisions
    gererCollisions();
    
    // Nettoyer les munitions sorties
    nettoyerMunitions();
    
    // Vérifier les conditions de fin de niveau
    if (niveauTermine()) {
        if (niveauActuel >= niveauManager->getNombreNiveaux()) {
            etatActuel = EtatJeu::Victoire;
        } else {
            niveauSuivant();
        }
    }
    
    // Mettre à jour l'affichage
    textScore.setString("Score: " + std::to_string(score));
    textVies.setString("Vies: " + std::to_string(vies));
    textNiveau.setString("Niveau: " + std::to_string(niveauActuel));
    
    // Mettre à jour la barre de vie
    float pourcentageVie = static_cast<float>(vies) / VIES_INITIALES;
    barreVie.setSize(sf::Vector2f(200 * pourcentageVie, 20));
    
    if (pourcentageVie > 0.6f) {
        barreVie.setFillColor(sf::Color::Green);
    } else if (pourcentageVie > 0.3f) {
        barreVie.setFillColor(sf::Color::Yellow);
    } else {
        barreVie.setFillColor(sf::Color::Red);
    }
}

void Game::gererCollisions() {
    // Collisions munition-brique
    for (auto& munition : munitions) {
        gererCollisionMunitionBrique(munition);
    }
    
    // Collisions munition-bordures d'écran
    for (auto it = munitions.begin(); it != munitions.end();) {
        sf::Vector2f pos = it->getPosition();
        
        if (pos.x < 0 || pos.x > LARGEUR_FENETRE || 
            pos.y < 0 || pos.y > HAUTEUR_FENETRE) {
            it = munitions.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::gererCollisionMunitionBrique(GameObject& munition) {
    sf::Vector2f posMunition = munition.getPosition();
    
    for (size_t i = 0; i < briques.size(); ++i) {
        if (!briques[i] || briques[i]->estDetruite()) {
            continue;
        }
        
        if (munition.collidesWith(*briques[i])) {
            // Calculer la position d'impact
            sf::Vector2f positionImpact = posMunition;
            
            // Traiter la destruction
            traiterDestructionBrique(i, positionImpact);
            
            // Marquer la munition pour suppression
            munition.setPosition(sf::Vector2f(-1000, -1000));
            
            break; // Une munition ne peut toucher qu'une brique à la fois
        }
    }
}

void Game::traiterDestructionBrique(size_t indiceBrique, sf::Vector2f positionImpact) {
    if (indiceBrique >= briques.size() || !briques[indiceBrique]) {
        return;
    }
    
    auto& brique = briques[indiceBrique];
    TypeBrique type = brique->getType();
    
    // Infliger des dégâts
    brique->subirDegats(1);
    
    // Si la brique est détruite
    if (brique->estDetruite()) {
        // Calculer le score selon le type
        int pointsGagnes = 0;
        switch (type) {
            case TypeBrique::Normal: pointsGagnes = 10; break;
            case TypeBrique::Resistant: pointsGagnes = 20; break;
            case TypeBrique::Fragile: pointsGagnes = 5; break;
            case TypeBrique::Explosive: pointsGagnes = 30; break;
            case TypeBrique::Bonus: pointsGagnes = 50; break;
            default: pointsGagnes = 10; break;
        }
        
        ajouterScore(pointsGagnes);
        
        // Effets visuels selon le type
        if (systemeParticules) {
            switch (type) {
                case TypeBrique::Explosive:
                    systemeParticules->ajouterExplosion(positionImpact, sf::Color::Red);
                    // TODO: Explosion damage aux briques voisines
                    break;
                    
                case TypeBrique::Bonus:
                    systemeParticules->ajouterEtincelles(positionImpact, sf::Color::Yellow);
                    // TODO: Effet bonus (points extra, vie, etc.)
                    break;
                    
                default:
                    systemeParticules->ajouterEtincelles(positionImpact, sf::Color::White);
                    break;
            }
        }
    }
}

void Game::ajouterScore(int points) {
    score += points;
}

void Game::perdreVie() {
    vies--;
    if (vies <= 0) {
        etatActuel = EtatJeu::GameOver;
    }
}

bool Game::niveauTermine() const {
    for (const auto& brique : briques) {
        if (brique && !brique->estDetruite() && 
            brique->getType() != TypeBrique::Indestructible) {
            return false;
        }
    }
    return true;
}

void Game::niveauSuivant() {
    niveauActuel++;
    reinitialiserNiveau();
}

void Game::reinitialiserNiveau() {
    // Nettoyer les munitions
    munitions.clear();
    
    // Nettoyer les briques
    briques.clear();
    
    // Générer le nouveau niveau
    if (niveauManager) {
        auto nouvellesBriques = niveauManager->genererNiveau(niveauActuel);
        
        // Convertir les positions en objets Brique
        for (const auto& info : nouvellesBriques) {
            auto brique = std::make_unique<Brique>(info.position, info.type);
            briques.push_back(std::move(brique));
        }
    }
    
    // Remettre le canon en position
    if (canon) {
        canon->setPosition(sf::Vector2f(LARGEUR_FENETRE / 2, HAUTEUR_FENETRE - 50));
        canon->recharger();
    }
}

void Game::nouveauJeu() {
    score = 0;
    vies = VIES_INITIALES;
    niveauActuel = 1;
    tempsJeu = 0.0f;
    etatActuel = EtatJeu::EnJeu;
    
    reinitialiserNiveau();
}

void Game::nettoyerMunitions() {
    munitions.erase(
        std::remove_if(munitions.begin(), munitions.end(), 
                      [](const GameObject& munition) {
                          sf::Vector2f pos = munition.getPosition();
                          return pos.x < -100 || pos.x > 1124 || 
                                 pos.y < -100 || pos.y > 868;
                      }),
        munitions.end()
    );
}

void Game::creerMunition(sf::Vector2f direction) {
    if (!canon) return;
    
    GameObject munition(canon->getPosition(), sf::Vector2f(5, 10));
    munition.setVelocity(direction * VITESSE_MUNITION);
    munition.setColor(sf::Color::Yellow);
    
    munitions.push_back(munition);
}

void Game::afficher() {
    window.clear(sf::Color::Black);
    
    switch (etatActuel) {
        case EtatJeu::Menu:
            afficherMenu();
            break;
            
        case EtatJeu::EnJeu:
        case EtatJeu::Pause:
            afficherJeu();
            break;
            
        case EtatJeu::Instructions:
            afficherInstructions();
            break;
            
        case EtatJeu::GameOver:
        case EtatJeu::Victoire:
            afficherGameOver();
            break;
    }
    
    window.display();
}

void Game::afficherMenu() {
    // Titre
    sf::Text titre;
    if (assetManager.getFont("default")) {
        titre.setFont(*assetManager.getFont("default"));
        titre.setString("CASSE-BRIQUES");
        titre.setCharacterSize(72);
        titre.setFillColor(sf::Color::Cyan);
        centrerTexte(titre, 200);
        window.draw(titre);
    }
    
    // Instructions du menu
    sf::Text instructions;
    if (assetManager.getFont("default")) {
        instructions.setFont(*assetManager.getFont("default"));
        instructions.setString("ENTREE - Jouer\nI - Instructions\nECHAP - Quitter");
        instructions.setCharacterSize(36);
        instructions.setFillColor(sf::Color::White);
        centrerTexte(instructions, 400);
        window.draw(instructions);
    }
    
    // Effets de particules
    if (systemeParticules) {
        systemeParticules->afficher(window);
    }
}

void Game::afficherJeu() {
    // Afficher les briques
    for (const auto& brique : briques) {
        if (brique && !brique->estDetruite()) {
            brique->afficher(window);
        }
    }
    
    // Afficher le canon
    if (canon) {
        canon->afficher(window);
    }
    
    // Afficher les munitions
    for (const auto& munition : munitions) {
        munition.afficher(window);
    }
    
    // Afficher les particules
    if (systemeParticules) {
        systemeParticules->afficher(window);
    }
    
    // Afficher l'UI
    afficherUI();
    
    // Afficher pause si nécessaire
    if (etatActuel == EtatJeu::Pause) {
        sf::Text textePause;
        if (assetManager.getFont("default")) {
            textePause.setFont(*assetManager.getFont("default"));
            textePause.setString("PAUSE\nECHAP pour continuer");
            textePause.setCharacterSize(48);
            textePause.setFillColor(sf::Color::Yellow);
            centrerTexte(textePause, HAUTEUR_FENETRE / 2);
            window.draw(textePause);
        }
    }
}

void Game::afficherUI() {
    // Textes de score, vies, niveau
    textScore.setPosition(10, 10);
    window.draw(textScore);
    
    textVies.setPosition(200, 10);
    window.draw(textVies);
    
    textNiveau.setPosition(400, 10);
    window.draw(textNiveau);
    
    // Barre de vie
    window.draw(fondBarreVie);
    window.draw(barreVie);
}

void Game::afficherInstructions() {
    sf::Text instructions;
    if (assetManager.getFont("default")) {
        instructions.setFont(*assetManager.getFont("default"));
        instructions.setString(
            "INSTRUCTIONS\n\n"
            "Souris - Viser\n"
            "ESPACE - Tirer\n"
            "R - Recommencer le niveau\n"
            "ECHAP - Menu/Pause\n\n"
            "Types de briques:\n"
            "Vert - Normal (1 coup)\n"
            "Bleu - Résistante (3 coups)\n"
            "Rouge - Fragile (1 coup, rapide)\n"
            "Gris - Indestructible\n"
            "Orange - Explosive\n"
            "Jaune - Bonus\n\n"
            "ECHAP pour retourner"
        );
        instructions.setCharacterSize(24);
        instructions.setFillColor(sf::Color::White);
        centrerTexte(instructions, 100);
        window.draw(instructions);
    }
}

void Game::afficherGameOver() {
    sf::Text message;
    if (assetManager.getFont("default")) {
        message.setFont(*assetManager.getFont("default"));
        
        if (etatActuel == EtatJeu::Victoire) {
            message.setString("VICTOIRE!\n\nScore: " + std::to_string(score) + 
                             "\nTemps: " + std::to_string((int)tempsJeu) + "s");
            message.setFillColor(sf::Color::Green);
        } else {
            message.setString("GAME OVER\n\nScore: " + std::to_string(score));
            message.setFillColor(sf::Color::Red);
        }
        
        message.setCharacterSize(48);
        centrerTexte(message, HAUTEUR_FENETRE / 2 - 100);
        window.draw(message);
        
        sf::Text continuer;
        continuer.setFont(*assetManager.getFont("default"));
        continuer.setString("ENTREE pour continuer");
        continuer.setCharacterSize(24);
        continuer.setFillColor(sf::Color::White);
        centrerTexte(continuer, HAUTEUR_FENETRE / 2 + 100);
        window.draw(continuer);
    }
    
    // Effets de particules
    if (systemeParticules) {
        systemeParticules->afficher(window);
    }
}

void Game::centrerTexte(sf::Text& text, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition((LARGEUR_FENETRE - bounds.width) / 2, y);
}