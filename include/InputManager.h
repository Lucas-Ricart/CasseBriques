#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <map>
#include <vector>
#include <string>

/**
 * @brief Gestionnaire avancé des entrées clavier et souris
 * 
 * Permet de lier des callbacks à des événements spécifiques :
 * - Touches du clavier (press, release, hold)
 * - Clics de souris avec détection zones
 * - Position de la souris avec sensibilité
 * - Raccourcis clavier composés
 */
class InputManager {
private:
    // Types de callbacks avancés
    using KeyCallback = std::function<void()>;
    using MouseCallback = std::function<void(const sf::Vector2f&)>;
    using MouseMoveCallback = std::function<void(const sf::Vector2f&, const sf::Vector2f&)>; // pos, delta
    
    // Maps des callbacks
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyPressCallbacks;
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyReleaseCallbacks;
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyHoldCallbacks;
    std::map<sf::Mouse::Button, std::vector<MouseCallback>> mouseClickCallbacks;
    std::map<sf::Mouse::Button, std::vector<MouseCallback>> mouseReleaseCallbacks;
    std::vector<MouseMoveCallback> mouseMoveCallbacks;
    
    // États des touches/boutons
    std::map<sf::Keyboard::Key, bool> keyStates;
    std::map<sf::Keyboard::Key, float> keyHoldTime;
    std::map<sf::Mouse::Button, bool> mouseStates;
    
    sf::Vector2f mousePosition;
    sf::Vector2f previousMousePosition;
    sf::Vector2f mouseDelta;
    sf::RenderWindow* window;
    
    // Configuration
    float mouseSensitivity;
    float keyHoldThreshold; // Temps avant déclenchement hold
    bool debugMode;

public:
    /**
     * @brief Constructeur de l'InputManager
     * @param win Référence vers la fenêtre de rendu
     * @param sensitivity Sensibilité de la souris (défaut: 1.0f)
     */
    InputManager(sf::RenderWindow& win, float sensitivity = 1.0f);

    // Gestion des événements
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);

    // Enregistrement des callbacks - basiques
    void bindKeyPress(sf::Keyboard::Key key, KeyCallback callback);
    void bindKeyRelease(sf::Keyboard::Key key, KeyCallback callback);
    void bindKeyHold(sf::Keyboard::Key key, KeyCallback callback);
    void bindMouseClick(sf::Mouse::Button button, MouseCallback callback);
    void bindMouseRelease(sf::Mouse::Button button, MouseCallback callback);
    void bindMouseMove(MouseMoveCallback callback);
    
    // Enregistrement des callbacks - avancés
    void bindKeyCombo(const std::vector<sf::Keyboard::Key>& keys, KeyCallback callback);
    void bindMouseZone(const sf::FloatRect& zone, sf::Mouse::Button button, KeyCallback callback);

    // Getters pour les états actuels
    bool isKeyPressed(sf::Keyboard::Key key) const;
    bool isKeyHeld(sf::Keyboard::Key key) const;
    bool isMouseButtonPressed(sf::Mouse::Button button) const;
    sf::Vector2f getMousePosition() const { return mousePosition; }
    sf::Vector2f getMouseDelta() const { return mouseDelta; }
    sf::Vector2f getMouseWorldPosition() const;

    // Configuration
    void setMouseSensitivity(float sensitivity) { mouseSensitivity = sensitivity; }
    void setKeyHoldThreshold(float threshold) { keyHoldThreshold = threshold; }
    void setDebugMode(bool debug) { debugMode = debug; }

    // Suppression des callbacks
    void clearAllCallbacks();
    void clearKeyCallbacks(sf::Keyboard::Key key);
    void clearMouseCallbacks(sf::Mouse::Button button);
    
    // Debug et utilitaires
    void printDebugInfo() const;
    std::string getKeyName(sf::Keyboard::Key key) const;

private:
    bool isMouseInZone(const sf::Vector2f& mousePos, const sf::FloatRect& zone) const;
    void updateMouseDelta();
};