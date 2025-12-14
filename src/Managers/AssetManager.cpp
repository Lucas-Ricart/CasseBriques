// src/Managers/AssetManager.cpp
#include "Managers/AssetManager.h"
#include <iostream>

AssetManager* AssetManager::instance = nullptr;

AssetManager& AssetManager::getInstance() {
    if (!instance) {
        instance = new AssetManager();
    }
    return *instance;
}

bool AssetManager::loadFont(const std::string& id, const std::string& path) {
    auto font = std::make_unique<sf::Font>();
    if (!font->loadFromFile(path)) {
        std::cerr << "Erreur: impossible de charger la police " << path << std::endl;
        return false;
    }
    fonts[id] = std::move(font);
    return true;
}

bool AssetManager::loadTexture(const std::string& id, const std::string& path) {
    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(path)) {
        std::cerr << "Erreur: impossible de charger la texture " << path << std::endl;
        return false;
    }
    texture->setSmooth(true);
    textures[id] = std::move(texture);
    return true;
}

bool AssetManager::loadSound(const std::string& id, const std::string& path) {
    auto sound = std::make_unique<sf::SoundBuffer>();
    if (!sound->loadFromFile(path)) {
        std::cerr << "Erreur: impossible de charger le son " << path << std::endl;
        return false;
    }
    sounds[id] = std::move(sound);
    return true;
}

sf::Font* AssetManager::getFont(const std::string& id) {
    auto it = fonts.find(id);
    return (it != fonts.end()) ? it->second.get() : nullptr;
}

sf::Texture* AssetManager::getTexture(const std::string& id) {
    auto it = textures.find(id);
    return (it != textures.end()) ? it->second.get() : nullptr;
}

sf::SoundBuffer* AssetManager::getSound(const std::string& id) {
    auto it = sounds.find(id);
    return (it != sounds.end()) ? it->second.get() : nullptr;
}

void AssetManager::clear() {
    textures.clear();
    fonts.clear();
    sounds.clear();
}