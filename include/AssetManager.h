#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <string>

/**
 * @brief Gestionnaire d'assets - Singleton pour charger et gérer les ressources
 */
class AssetManager {
private:
    // Maps pour stocker les ressources
    std::map<std::string, std::unique_ptr<sf::Texture>> textures;
    std::map<std::string, std::unique_ptr<sf::Font>> fonts;
    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> soundBuffers;
    
    // Singleton
    static std::unique_ptr<AssetManager> instance;
    AssetManager() = default;

public:
    /**
     * @brief Obtient l'instance unique de l'AssetManager
     * @return Instance du gestionnaire
     */
    static AssetManager& getInstance();
    
    // Empêcher la copie
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    /**
     * @brief Charge une texture depuis un fichier
     * @param id Identifiant unique pour la texture
     * @param filename Chemin vers le fichier
     * @return true si le chargement a réussi
     */
    bool chargerTexture(const std::string& id, const std::string& filename);

    /**
     * @brief Charge une police depuis un fichier
     * @param id Identifiant unique pour la police
     * @param filename Chemin vers le fichier
     * @return true si le chargement a réussi
     */
    bool chargerFont(const std::string& id, const std::string& filename);

    /**
     * @brief Charge un son depuis un fichier
     * @param id Identifiant unique pour le son
     * @param filename Chemin vers le fichier
     * @return true si le chargement a réussi
     */
    bool chargerSound(const std::string& id, const std::string& filename);

    /**
     * @brief Obtient une texture chargée
     * @param id Identifiant de la texture
     * @return Référence vers la texture ou nullptr si non trouvée
     */
    sf::Texture* getTexture(const std::string& id);

    /**
     * @brief Obtient une police chargée
     * @param id Identifiant de la police
     * @return Référence vers la police ou nullptr si non trouvée
     */
    sf::Font* getFont(const std::string& id);

    /**
     * @brief Obtient un buffer son chargé
     * @param id Identifiant du son
     * @return Référence vers le buffer ou nullptr si non trouvé
     */
    sf::SoundBuffer* getSoundBuffer(const std::string& id);

    /**
     * @brief Supprime une texture de la mémoire
     * @param id Identifiant de la texture
     */
    void supprimerTexture(const std::string& id);

    /**
     * @brief Supprime toutes les ressources de la mémoire
     */
    void supprimerTout();

    /**
     * @brief Charge toutes les ressources par défaut du jeu
     * @return true si tous les chargements ont réussi
     */
    bool chargerRessourcesDefaut();

    /**
     * @brief Affiche les informations sur les ressources chargées
     */
    void afficherStatistiques() const;
};