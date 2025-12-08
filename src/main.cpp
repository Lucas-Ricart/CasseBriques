#include <iostream>
#include <exception>
#include "Game.h"

/**
 * @brief Point d'entrée principal du jeu Casse-Briques
 * @param argc Nombre d'arguments de ligne de commande
 * @param argv Arguments de ligne de commande
 * @return Code de sortie (0 = succès)
 */
int main(int argc, char* argv[]) {
    std::cout << "=== CASSE-BRIQUES SFML ===" << std::endl;
    std::cout << "Version 1.0 - Jeu complet" << std::endl;
    std::cout << "=========================" << std::endl;
    
    try {
        // Créer l'instance du jeu
        Game jeu;
        
        // Initialiser le jeu
        if (!jeu.initialiser()) {
            std::cerr << "Erreur: Échec de l'initialisation du jeu" << std::endl;
            return -1;
        }
        
        std::cout << "Démarrage du jeu..." << std::endl;
        
        // Lancer la boucle principale
        jeu.executer();
        
        std::cout << "Jeu terminé normalement." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Erreur fatale: " << e.what() << std::endl;
        return -1;
        
    } catch (...) {
        std::cerr << "Erreur inconnue survenue pendant l'exécution" << std::endl;
        return -1;
    }
    
    return 0;
}