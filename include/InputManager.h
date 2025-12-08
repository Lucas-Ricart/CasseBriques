#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <map>
#include <vector>

/**
 * @brief Gestionnaire des entrées clavier et souris
 * 
 * Permet de lier des callbacks à des événements spécifiques :
 * - Touches du clavier
 * - Clics de souris
 * - Position de la souris
 */
class InputManager {
private:
    // Types de callbacks
    using KeyCallback = std::function<void()>;
    using MouseCallback = std::function<void(const sf::Vector2f&)>;
    
    // Maps des callbacks
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyPressCallbacks;
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyReleaseCallbacks;
    std::map<sf::Mouse::Button, std::vector<MouseCallback>> mouseClickCallbacks;
    std::map<sf::Mouse::Button, std::vector<MouseCallback>> mouseReleaseCallbacks;
    
    // États des touches/boutons
    std::map<sf::Keyboard::Key, bool> keyStates;
    std::map<sf::Mouse::Button, bool> mouseStates;
    
    sf::Vector2f mousePosition;
    sf::RenderWindow* window;

public:
    /**
     * @brief Constructeur de l'InputManager
     * @param win Référence vers la fenêtre de rendu
     */
    InputManager(sf::RenderWindow& win);

    // Gestion des événements
    void handleEvent(const sf::Event& event);
    void update();

    // Enregistrement des callbacks
    void bindKeyPress(sf::Keyboard::Key key, KeyCallback callback);
    void bindKeyRelease(sf::Keyboard::Key key, KeyCallback callback);
    void bindMouseClick(sf::Mouse::Button button, MouseCallback callback);
    void bindMouseRelease(sf::Mouse::Button button, MouseCallback callback);

    // Getters pour les états actuels
    bool isKeyPressed(sf::Keyboard::Key key) const;
    bool isMouseButtonPressed(sf::Mouse::Button button) const;
    sf::Vector2f getMousePosition() const { return mousePosition; }
    sf::Vector2f getMouseWorldPosition() const;

    // Suppression des callbacks
    void clearAllCallbacks();
};