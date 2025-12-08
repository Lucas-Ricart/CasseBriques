#include "InputManager.h"

InputManager::InputManager(sf::RenderWindow& win) : window(&win) {
    // Initialisation de la position de la souris
    mousePosition = sf::Vector2f(sf::Mouse::getPosition(win));
}

void InputManager::handleEvent(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::KeyPressed: {
            keyStates[event.key.code] = true;
            
            // Exécuter les callbacks de pression
            auto it = keyPressCallbacks.find(event.key.code);
            if (it != keyPressCallbacks.end()) {
                for (const auto& callback : it->second) {
                    callback();
                }
            }
            break;
        }
        
        case sf::Event::KeyReleased: {
            keyStates[event.key.code] = false;
            
            // Exécuter les callbacks de relâchement
            auto it = keyReleaseCallbacks.find(event.key.code);
            if (it != keyReleaseCallbacks.end()) {
                for (const auto& callback : it->second) {
                    callback();
                }
            }
            break;
        }
        
        case sf::Event::MouseButtonPressed: {
            mouseStates[event.mouseButton.button] = true;
            mousePosition = sf::Vector2f(
                static_cast<float>(event.mouseButton.x),
                static_cast<float>(event.mouseButton.y)
            );
            
            // Exécuter les callbacks de clic
            auto it = mouseClickCallbacks.find(event.mouseButton.button);
            if (it != mouseClickCallbacks.end()) {
                for (const auto& callback : it->second) {
                    callback(mousePosition);
                }
            }
            break;
        }
        
        case sf::Event::MouseButtonReleased: {
            mouseStates[event.mouseButton.button] = false;
            mousePosition = sf::Vector2f(
                static_cast<float>(event.mouseButton.x),
                static_cast<float>(event.mouseButton.y)
            );
            
            // Exécuter les callbacks de relâchement souris
            auto it = mouseReleaseCallbacks.find(event.mouseButton.button);
            if (it != mouseReleaseCallbacks.end()) {
                for (const auto& callback : it->second) {
                    callback(mousePosition);
                }
            }
            break;
        }
        
        case sf::Event::MouseMoved: {
            mousePosition = sf::Vector2f(
                static_cast<float>(event.mouseMove.x),
                static_cast<float>(event.mouseMove.y)
            );
            break;
        }
        
        default:
            break;
    }
}

void InputManager::update() {
    // Mise à jour de la position de la souris
    if (window) {
        sf::Vector2i mousePixelPos = sf::Mouse::getPosition(*window);
        mousePosition = sf::Vector2f(
            static_cast<float>(mousePixelPos.x),
            static_cast<float>(mousePixelPos.y)
        );
    }
}

void InputManager::bindKeyPress(sf::Keyboard::Key key, KeyCallback callback) {
    keyPressCallbacks[key].push_back(callback);
}

void InputManager::bindKeyRelease(sf::Keyboard::Key key, KeyCallback callback) {
    keyReleaseCallbacks[key].push_back(callback);
}

void InputManager::bindMouseClick(sf::Mouse::Button button, MouseCallback callback) {
    mouseClickCallbacks[button].push_back(callback);
}

void InputManager::bindMouseRelease(sf::Mouse::Button button, MouseCallback callback) {
    mouseReleaseCallbacks[button].push_back(callback);
}

bool InputManager::isKeyPressed(sf::Keyboard::Key key) const {
    auto it = keyStates.find(key);
    return (it != keyStates.end()) ? it->second : false;
}

bool InputManager::isMouseButtonPressed(sf::Mouse::Button button) const {
    auto it = mouseStates.find(button);
    return (it != mouseStates.end()) ? it->second : false;
}

sf::Vector2f InputManager::getMouseWorldPosition() const {
    // Pour l'instant, position souris = position monde
    // Dans un jeu avec caméra, il faudrait convertir via la vue
    return mousePosition;
}

void InputManager::clearAllCallbacks() {
    keyPressCallbacks.clear();
    keyReleaseCallbacks.clear();
    mouseClickCallbacks.clear();
    mouseReleaseCallbacks.clear();
}