// include/Managers/AssetManager.h
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <string>

class AssetManager {
private:
    static AssetManager* instance;
    
    std::map<std::string, std::unique_ptr<sf::Texture>> textures;
    std::map<std::string, std::unique_ptr<sf::Font>> fonts;
    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> sounds;
    
    AssetManager() = default;

public:
    static AssetManager& getInstance();
    
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
    
    bool loadFont(const std::string& id, const std::string& path);
    bool loadTexture(const std::string& id, const std::string& path);
    bool loadSound(const std::string& id, const std::string& path);
    
    sf::Font* getFont(const std::string& id);
    sf::Texture* getTexture(const std::string& id);
    sf::SoundBuffer* getSound(const std::string& id);
    
    void clear();
};