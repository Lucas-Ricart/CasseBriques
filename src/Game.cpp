#include "Game.h"
#include "Canon.h"
#include "Balle.h"
#include "Brique.h"
#include <iostream>

Game::Game() 
    : window(sf::VideoMode(LARGEUR_ECRAN, HAUTEUR_ECRAN), "Casse-Briques"), 
      inputManager(window), isRunning(false), gameWon(false), gameLost(false) {
    window.setFramerateLimit(60);
    
    initializeGame();
}

Game::~Game() {
    // Nettoyage automatique grâce aux smart pointers
}

void Game::run() {
    isRunning = true;
    
    std::cout << "=== Casse-Briques Démarré ===" << std::endl;
    std::cout << "Contrôles:" << std::endl;
    std::cout << "- Souris : Viser le canon" << std::endl;
    std::cout << "- Clic gauche : Tirer" << std::endl;
    std::cout << "- Échap : Quitter" << std::endl;
    std::cout << "- R : Redémarrer" << std::endl;
    
    while (isRunning && window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        handleEvents();
        update(deltaTime);
        render();
        
        checkGameState();
    }
}

void Game::initializeGame() {
    initializeCanon();
    initializeBriques();
    setupInputCallbacks();
    
    // Réinitialiser les états
    gameWon = false;
    gameLost = false;
    balles.clear();
}

void Game::initializeCanon() {
    canon = std::make_unique<Canon>(LARGEUR_ECRAN, HAUTEUR_ECRAN);
}

void Game::initializeBriques() {
    grilleBriques.clear();
    grilleBriques.resize(LIGNES_BRIQUES);
    
    sf::Vector2f dimensionsBrique = Brique::getDimensions();
    float largeurTotale = COLONNES_BRIQUES * dimensionsBrique.x + (COLONNES_BRIQUES - 1) * ESPACEMENT_BRIQUES;
    float offsetX = (LARGEUR_ECRAN - largeurTotale) / 2.0f;
    float offsetY = 50.0f; // Marge du haut
    
    for (int ligne = 0; ligne < LIGNES_BRIQUES; ++ligne) {
        grilleBriques[ligne].resize(COLONNES_BRIQUES);
        
        for (int colonne = 0; colonne < COLONNES_BRIQUES; ++colonne) {
            float x = offsetX + colonne * (dimensionsBrique.x + ESPACEMENT_BRIQUES) + dimensionsBrique.x / 2.0f;
            float y = offsetY + ligne * (dimensionsBrique.y + ESPACEMENT_BRIQUES) + dimensionsBrique.y / 2.0f;
            
            // Varier les points de vie selon la ligne (plus difficile en haut)
            int pointsVie = 1;
            if (ligne < 2) pointsVie = 3;      // Lignes du haut : 3 PV
            else if (ligne < 5) pointsVie = 2;  // Lignes du milieu : 2 PV
            
            grilleBriques[ligne][colonne] = std::make_unique<Brique>(sf::Vector2f(x, y), pointsVie);
        }
    }
    
    std::cout << "Grille de briques créée : " << LIGNES_BRIQUES << "x" << COLONNES_BRIQUES << std::endl;
}

void Game::setupInputCallbacks() {
    // Clic gauche pour tirer
    inputManager.bindMouseClick(sf::Mouse::Left, [this](const sf::Vector2f& mousePos) {
        onMouseClick(mousePos);
    });
    
    // Échap pour quitter
    inputManager.bindKeyPress(sf::Keyboard::Escape, [this]() {
        isRunning = false;
    });
    
    // R pour redémarrer
    inputManager.bindKeyPress(sf::Keyboard::R, [this]() {
        resetGame();
    });
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            isRunning = false;
        }
        
        inputManager.handleEvent(event);
    }
    
    inputManager.update();
}

void Game::update(float deltaTime) {
    if (gameWon || gameLost) {
        return; // Pause si jeu terminé
    }
    
    // Mise à jour du canon (vise la souris)
    onMouseMove();
    canon->update(deltaTime);
    
    // Mise à jour des balles
    updateBalles(deltaTime);
    
    // Vérification des collisions
    checkCollisions();
    
    // Nettoyage des objets détruits
    removeDestroyedObjects();
}

void Game::render() {
    window.clear(sf::Color::Black);
    
    // Dessiner le canon
    canon->draw(window);
    
    // Dessiner les briques
    for (auto& ligne : grilleBriques) {
        for (auto& brique : ligne) {
            if (brique && !brique->estDetruite()) {
                brique->draw(window);
            }
        }
    }
    
    // Dessiner les balles
    for (auto& balle : balles) {
        if (balle->getIsActive()) {
            balle->draw(window);
        }
    }
    
    // Affichage des messages de fin
    if (gameWon || gameLost) {
        sf::Font font; // Pour un vrai jeu, il faudrait charger une police
        // Ici on simule juste avec du texte console
        static bool messageShown = false;
        if (!messageShown) {
            if (gameWon) {
                std::cout << "\n🎉 VICTOIRE ! Toutes les briques détruites ! 🎉" << std::endl;
            } else if (gameLost) {
                std::cout << "\n💥 DÉFAITE ! Plus de balles en jeu ! 💥" << std::endl;
            }
            std::cout << "Appuyez sur R pour redémarrer ou Échap pour quitter." << std::endl;
            messageShown = true;
        }
    }
    
    window.display();
}

void Game::updateBalles(float deltaTime) {
    for (auto& balle : balles) {
        if (balle->getIsActive()) {
            balle->update(deltaTime);
        }
    }
}

void Game::checkCollisions() {
    // Collision balles-briques
    for (auto& balle : balles) {
        if (!balle->getIsActive()) continue;
        
        for (auto& ligne : grilleBriques) {
            for (auto& brique : ligne) {
                if (brique && !brique->estDetruite() && balle->collidesWith(*brique)) {
                    // Collision détectée !
                    brique->hit();
                    
                    // Calcul de la normale de rebond (simplifiée)
                    sf::Vector2f ballPos = balle->getPosition();
                    sf::Vector2f brickPos = brique->getPosition();
                    sf::Vector2f normal(ballPos.x - brickPos.x, ballPos.y - brickPos.y);
                    
                    // Rebond simple (vertical ou horizontal selon la position)
                    sf::FloatRect brickRect = brique->getBoundingBox();
                    sf::FloatRect ballRect = balle->getBoundingBox();
                    
                    float overlapX = std::min(ballRect.left + ballRect.width - brickRect.left,
                                            brickRect.left + brickRect.width - ballRect.left);
                    float overlapY = std::min(ballRect.top + ballRect.height - brickRect.top,
                                            brickRect.top + brickRect.height - ballRect.top);
                    
                    if (overlapX < overlapY) {
                        balle->bounceHorizontal(); // Rebond horizontal
                    } else {
                        balle->bounceVertical();   // Rebond vertical
                    }
                    
                    break; // Une seule collision par frame pour cette balle
                }
            }
        }
    }
}

void Game::checkGameState() {
    // Vérifier victoire (toutes briques détruites)
    if (areAllBriquesDetruites()) {
        gameWon = true;
        return;
    }
    
    // Vérifier défaite (plus de balles actives et canon ne peut pas tirer)
    bool hasBallActive = false;
    for (auto& balle : balles) {
        if (balle->getIsActive()) {
            hasBallActive = true;
            break;
        }
    }
    
    if (!hasBallActive && !canon->canShootBall()) {
        gameLost = true;
    }
}

void Game::removeDestroyedObjects() {
    // Supprimer les balles inactives
    balles.erase(
        std::remove_if(balles.begin(), balles.end(), 
                      [](const std::unique_ptr<Balle>& balle) {
                          return !balle->getIsActive();
                      }),
        balles.end()
    );
}

void Game::onMouseClick(const sf::Vector2f& mousePos) {
    if (gameWon || gameLost) return;
    
    // Tirer si le canon peut tirer
    if (canon->canShootBall()) {
        sf::Vector2f spawnPos = canon->getBulletSpawnPosition();
        sf::Vector2f direction = canon->getShootDirection();
        
        auto nouvelleBalle = std::make_unique<Balle>(spawnPos, direction, LARGEUR_ECRAN, HAUTEUR_ECRAN);
        balles.push_back(std::move(nouvelleBalle));
        
        canon->shoot(); // Met le canon en cooldown
        
        std::cout << "Tir ! (" << balles.size() << " balle(s) en jeu)" << std::endl;
    }
}

void Game::onMouseMove() {
    sf::Vector2f mousePos = inputManager.getMousePosition();
    canon->aimAt(mousePos);
}

bool Game::areAllBriquesDetruites() const {
    for (const auto& ligne : grilleBriques) {
        for (const auto& brique : ligne) {
            if (brique && !brique->estDetruite()) {
                return false;
            }
        }
    }
    return true;
}

void Game::resetGame() {
    std::cout << "\n🔄 Redémarrage du jeu..." << std::endl;
    initializeGame();
}