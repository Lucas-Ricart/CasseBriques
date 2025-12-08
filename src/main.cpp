#include <iostream>
#include "Game.h"

int main() {
    try {
        std::cout << "=== Casse-Briques : Démarrage ===" << std::endl;
        std::cout << "Initialisation du jeu..." << std::endl;
        
        // Créer et lancer le jeu
        Game game;
        game.run();
        
        std::cout << "\n=== Jeu terminé ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}