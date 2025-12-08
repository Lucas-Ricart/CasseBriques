#include "InputManager.h"
#include <iostream>

InputManager::InputManager(sf::RenderWindow& win, float sensitivity) 
    : window(&win), mouseSensitivity(sensitivity), keyHoldThreshold(0.5f), debugMode(false) {
    // Initialisation de la position de la souris
    mousePosition = sf::Vector2f(sf::Mouse::getPosition(win));
    previousMousePosition = mousePosition;
    mouseDelta = sf::Vector2f(0.0f, 0.0f);
}

void InputManager::handleEvent(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::KeyPressed: {
            if (keyStates[event.key.code] == false) { // Première pression
                keyStates[event.key.code] = true;
                keyHoldTime[event.key.code] = 0.0f;
                
                // Exécuter les callbacks de pression
                auto it = keyPressCallbacks.find(event.key.code);
                if (it != keyPressCallbacks.end()) {
                    for (const auto& callback : it->second) {
                        callback();
                    }
                }
                
                if (debugMode) {
                    std::cout << "[InputManager] Key pressed: " << getKeyName(event.key.code) << std::endl;
                }
            }
            break;
        }
        
        case sf::Event::KeyReleased: {
            keyStates[event.key.code] = false;
            keyHoldTime[event.key.code] = 0.0f;
            
            // Exécuter les callbacks de relâchement
            auto it = keyReleaseCallbacks.find(event.key.code);
            if (it != keyReleaseCallbacks.end()) {
                for (const auto& callback : it->second) {
                    callback();
                }
            }
            
            if (debugMode) {
                std::cout << "[InputManager] Key released: " << getKeyName(event.key.code) << std::endl;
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
            
            if (debugMode) {
                std::cout << "[InputManager] Mouse clicked at (" << mousePosition.x << ", " << mousePosition.y << ")" << std::endl;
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
            previousMousePosition = mousePosition;
            mousePosition = sf::Vector2f(
                static_cast<float>(event.mouseMove.x),
                static_cast<float>(event.mouseMove.y)
            );
            updateMouseDelta();
            
            // Exécuter les callbacks de mouvement souris
            for (const auto& callback : mouseMoveCallbacks) {
                callback(mousePosition, mouseDelta);
            }
            break;
        }
        
        default:
            break;
    }
}

void InputManager::update(float deltaTime) {
    // Mise à jour des temps de maintien des touches
    for (auto& pair : keyHoldTime) {
        if (keyStates[pair.first]) {
            pair.second += deltaTime;
            
            // Déclencher les callbacks de maintien si le seuil est atteint
            if (pair.second >= keyHoldThreshold) {
                auto it = keyHoldCallbacks.find(pair.first);
                if (it != keyHoldCallbacks.end()) {
                    for (const auto& callback : it->second) {
                        callback();
                    }
                }
            }
        }
    }
    
    // Mise à jour de la position de la souris
    if (window) {
        sf::Vector2i mousePixelPos = sf::Mouse::getPosition(*window);
        previousMousePosition = mousePosition;
        mousePosition = sf::Vector2f(
            static_cast<float>(mousePixelPos.x),
            static_cast<float>(mousePixelPos.y)
        );
        updateMouseDelta();
    }
}

void InputManager::updateMouseDelta() {
    mouseDelta.x = (mousePosition.x - previousMousePosition.x) * mouseSensitivity;
    mouseDelta.y = (mousePosition.y - previousMousePosition.y) * mouseSensitivity;
}

void InputManager::bindKeyPress(sf::Keyboard::Key key, KeyCallback callback) {
    keyPressCallbacks[key].push_back(callback);
}

void InputManager::bindKeyRelease(sf::Keyboard::Key key, KeyCallback callback) {
    keyReleaseCallbacks[key].push_back(callback);
}

void InputManager::bindKeyHold(sf::Keyboard::Key key, KeyCallback callback) {
    keyHoldCallbacks[key].push_back(callback);
}

void InputManager::bindMouseClick(sf::Mouse::Button button, MouseCallback callback) {
    mouseClickCallbacks[button].push_back(callback);
}

void InputManager::bindMouseRelease(sf::Mouse::Button button, MouseCallback callback) {
    mouseReleaseCallbacks[button].push_back(callback);
}

void InputManager::bindMouseMove(MouseMoveCallback callback) {
    mouseMoveCallbacks.push_back(callback);
}

void InputManager::bindKeyCombo(const std::vector<sf::Keyboard::Key>& keys, KeyCallback callback) {
    // Pour cette implémentation simplifiée, on lie seulement à la dernière touche du combo
    // Dans une implémentation complète, il faudrait vérifier que toutes les touches sont pressées
    if (!keys.empty()) {
        bindKeyPress(keys.back(), [this, keys, callback]() {
            bool allPressed = true;
            for (const auto& key : keys) {
                if (!isKeyPressed(key)) {
                    allPressed = false;
                    break;
                }
            }
            if (allPressed) {
                callback();
            }
        });
    }
}

void InputManager::bindMouseZone(const sf::FloatRect& zone, sf::Mouse::Button button, KeyCallback callback) {
    bindMouseClick(button, [this, zone, callback](const sf::Vector2f& mousePos) {
        if (isMouseInZone(mousePos, zone)) {
            callback();
        }
    });
}

bool InputManager::isKeyPressed(sf::Keyboard::Key key) const {
    auto it = keyStates.find(key);
    return (it != keyStates.end()) ? it->second : false;
}

bool InputManager::isKeyHeld(sf::Keyboard::Key key) const {
    auto holdIt = keyHoldTime.find(key);
    return (holdIt != keyHoldTime.end()) && (holdIt->second >= keyHoldThreshold);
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
    keyHoldCallbacks.clear();
    mouseClickCallbacks.clear();
    mouseReleaseCallbacks.clear();
    mouseMoveCallbacks.clear();
}

void InputManager::clearKeyCallbacks(sf::Keyboard::Key key) {
    keyPressCallbacks.erase(key);
    keyReleaseCallbacks.erase(key);
    keyHoldCallbacks.erase(key);
}

void InputManager::clearMouseCallbacks(sf::Mouse::Button button) {
    mouseClickCallbacks.erase(button);
    mouseReleaseCallbacks.erase(button);
}

void InputManager::printDebugInfo() const {
    std::cout << "=== InputManager Debug Info ===" << std::endl;
    std::cout << "Mouse Position: (" << mousePosition.x << ", " << mousePosition.y << ")" << std::endl;
    std::cout << "Mouse Delta: (" << mouseDelta.x << ", " << mouseDelta.y << ")" << std::endl;
    std::cout << "Mouse Sensitivity: " << mouseSensitivity << std::endl;
    
    std::cout << "Active Keys: ";
    for (const auto& pair : keyStates) {
        if (pair.second) {
            std::cout << getKeyName(pair.first) << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Active Mouse Buttons: ";
    for (const auto& pair : mouseStates) {
        if (pair.second) {
            std::cout << "Button" << static_cast<int>(pair.first) << " ";
        }
    }
    std::cout << std::endl;
}

std::string InputManager::getKeyName(sf::Keyboard::Key key) const {
    switch (key) {
        case sf::Keyboard::Escape: return "Escape";
        case sf::Keyboard::Space: return "Space";
        case sf::Keyboard::Enter: return "Enter";
        case sf::Keyboard::R: return "R";
        case sf::Keyboard::W: return "W";
        case sf::Keyboard::A: return "A";
        case sf::Keyboard::S: return "S";
        case sf::Keyboard::D: return "D";
        default: return "Unknown(" + std::to_string(static_cast<int>(key)) + ")";
    }
}

bool InputManager::isMouseInZone(const sf::Vector2f& mousePos, const sf::FloatRect& zone) const {
    return zone.contains(mousePos);
}