// include/Core/InputManager.h
#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <map>
#include <vector>

class InputManager {
public:
    using KeyCallback = std::function<void()>;
    using MouseCallback = std::function<void(sf::Vector2f)>;
    
private:
    sf::RenderWindow* window;
    
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyPressCallbacks;
    std::map<sf::Keyboard::Key, std::vector<KeyCallback>> keyReleaseCallbacks;
    std::map<sf::Mouse::Button, std::vector<MouseCallback>> mouseClickCallbacks;
    
    std::map<sf::Keyboard::Key, bool> keyStates;
    sf::Vector2f mousePosition;

public:
    explicit InputManager(sf::RenderWindow* win);
    
    void handleEvent(const sf::Event& event);
    void update();
    
    // Enregistrement de callbacks
    void onKeyPressed(sf::Keyboard::Key key, KeyCallback callback);
    void onKeyReleased(sf::Keyboard::Key key, KeyCallback callback);
    void onMouseClick(sf::Mouse::Button button, MouseCallback callback);
    
    // États
    bool isKeyPressed(sf::Keyboard::Key key) const;
    sf::Vector2f getMousePosition() const { return mousePosition; }
};