#include "AssetManager.h"
#include <iostream>

// Initialisation statique
std::unique_ptr<AssetManager> AssetManager::instance = nullptr;

AssetManager& AssetManager::getInstance() {
    if (!instance) {
        instance = std::unique_ptr<AssetManager>(new AssetManager());
    }
    return *instance;
}

bool AssetManager::chargerTexture(const std::string& id, const std::string& filename) {
    auto texture = std::make_unique<sf::Texture>();
    
    if (!texture->loadFromFile(filename)) {
        std::cerr << "Erreur: Impossible de charger la texture " << filename << std::endl;
        return false;
    }
    
    // Configurer la texture
    texture->setSmooth(true); // Lissage pour de meilleurs visuels
    
    textures[id] = std::move(texture);
    std::cout << "Texture '" << id << "' chargée depuis " << filename << std::endl;
    return true;
}

bool AssetManager::chargerFont(const std::string& id, const std::string& filename) {
    auto font = std::make_unique<sf::Font>();
    
    if (!font->loadFromFile(filename)) {
        std::cerr << "Erreur: Impossible de charger la police " << filename << std::endl;
        return false;
    }
    
    fonts[id] = std::move(font);
    std::cout << "Police '" << id << "' chargée depuis " << filename << std::endl;
    return true;
}

bool AssetManager::chargerSound(const std::string& id, const std::string& filename) {
    auto soundBuffer = std::make_unique<sf::SoundBuffer>();
    
    if (!soundBuffer->loadFromFile(filename)) {
        std::cerr << "Erreur: Impossible de charger le son " << filename << std::endl;
        return false;
    }
    
    soundBuffers[id] = std::move(soundBuffer);
    std::cout << "Son '" << id << "' chargé depuis " << filename << std::endl;
    return true;
}

sf::Texture* AssetManager::getTexture(const std::string& id) {
    auto it = textures.find(id);
    if (it != textures.end()) {
        return it->second.get();
    }
    
    std::cerr << "Avertissement: Texture '" << id << "' non trouvée" << std::endl;
    return nullptr;
}

sf::Font* AssetManager::getFont(const std::string& id) {
    auto it = fonts.find(id);
    if (it != fonts.end()) {
        return it->second.get();
    }
    
    std::cerr << "Avertissement: Police '" << id << "' non trouvée" << std::endl;
    return nullptr;
}

sf::SoundBuffer* AssetManager::getSoundBuffer(const std::string& id) {
    auto it = soundBuffers.find(id);
    if (it != soundBuffers.end()) {
        return it->second.get();
    }
    
    std::cerr << "Avertissement: Son '" << id << "' non trouvé" << std::endl;
    return nullptr;
}

void AssetManager::supprimerTexture(const std::string& id) {
    auto it = textures.find(id);
    if (it != textures.end()) {
        textures.erase(it);
        std::cout << "Texture '" << id << "' supprimée" << std::endl;
    }
}

void AssetManager::supprimerTout() {
    textures.clear();
    fonts.clear();
    soundBuffers.clear();
    std::cout << "Toutes les ressources ont été supprimées" << std::endl;
}

bool AssetManager::chargerRessourcesDefaut() {
    bool toutCharge = true;
    
    std::cout << "Chargement des ressources par défaut..." << std::endl;
    
    // Note: Pour un jeu complet, vous pourriez charger des textures réelles ici
    // Pour l'instant, nous utiliserons des formes géométriques générées par code
    
    // Essayer de charger une police système ou par défaut
    // Windows - chercher une police système
    if (!chargerFont("default", "C:/Windows/Fonts/arial.ttf")) {
        if (!chargerFont("default", "C:/Windows/Fonts/calibri.ttf")) {
            if (!chargerFont("default", "C:/Windows/Fonts/tahoma.ttf")) {
                std::cerr << "Avertissement: Aucune police système trouvée" << std::endl;
                toutCharge = false;
            }
        }
    }
    
    // Pour les sons, nous pourrions générer des tons simples
    // ou utiliser des fichiers .wav basiques si disponibles
    
    if (toutCharge) {
        std::cout << "Toutes les ressources par défaut ont été chargées avec succès!" << std::endl;
    } else {
        std::cout << "Certaines ressources n'ont pas pu être chargées (fonctionnalité limitée)" << std::endl;
    }
    
    return toutCharge;
}

void AssetManager::afficherStatistiques() const {
    std::cout << "\n=== STATISTIQUES ASSET MANAGER ===" << std::endl;
    std::cout << "Textures chargées: " << textures.size() << std::endl;
    
    for (const auto& pair : textures) {
        const auto& texture = pair.second;
        std::cout << "  - '" << pair.first << "' (" 
                  << texture->getSize().x << "x" << texture->getSize().y << ")" << std::endl;
    }
    
    std::cout << "Polices chargées: " << fonts.size() << std::endl;
    for (const auto& pair : fonts) {
        std::cout << "  - '" << pair.first << "'" << std::endl;
    }
    
    std::cout << "Sons chargés: " << soundBuffers.size() << std::endl;
    for (const auto& pair : soundBuffers) {
        const auto& buffer = pair.second;
        std::cout << "  - '" << pair.first << "' (" 
                  << buffer->getDuration().asSeconds() << "s)" << std::endl;
    }
    std::cout << "=================================" << std::endl;
}