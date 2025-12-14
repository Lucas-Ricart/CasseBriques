// src/main.cpp
#include "Game/CasseBriquesGame.h"
#include <iostream>
#include <exception>

int main() {
    std::cout << "=== CASSE-BRIQUES ===" << std::endl;
    std::cout << "Chargement..." << std::endl;
    
    try {
        CasseBriquesGame game;
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur fatale: " << e.what() << std::endl;
        return -1;
    }
    
    std::cout << "Jeu terminé." << std::endl;
    return 0;
}
