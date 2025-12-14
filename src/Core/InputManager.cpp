// src/Core/InputManager.cpp
#include "Core/InputManager.h"

InputManager::InputManager(sf::RenderWindow* win) : window(win) {}

void InputManager::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        keyStates[event.key.code] = true;
        
        auto it = keyPressCallbacks.find(event.key.code);
        if (it != keyPressCallbacks.end()) {
            for (auto& callback : it->second) {
                callback();
            }
        }
    }
    else if (event.type == sf::Event::KeyReleased) {
        keyStates[event.key.code] = false;
        
        auto it = keyReleaseCallbacks.find(event.key.code);
        if (it != keyReleaseCallbacks.end()) {
            for (auto& callback : it->second) {
                callback();
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed) {
        mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
        
        auto it = mouseClickCallbacks.find(event.mouseButton.button);
        if (it != mouseClickCallbacks.end()) {
            for (auto& callback : it->second) {
                callback(mousePosition);
            }
        }
    }
    else if (event.type == sf::Event::MouseMoved) {
        mousePosition = sf::Vector2f(event.mouseMove.x, event.mouseMove.y);
    }
}

void InputManager::update() {
    if (window) {
        sf::Vector2i pixelPos = sf::Mouse::getPosition(*window);
        mousePosition = sf::Vector2f(pixelPos.x, pixelPos.y);
    }
}

void InputManager::onKeyPressed(sf::Keyboard::Key key, KeyCallback callback) {
    keyPressCallbacks[key].push_back(callback);
}

void InputManager::onKeyReleased(sf::Keyboard::Key key, KeyCallback callback) {
    keyReleaseCallbacks[key].push_back(callback);
}

void InputManager::onMouseClick(sf::Mouse::Button button, MouseCallback callback) {
    mouseClickCallbacks[button].push_back(callback);
}

bool InputManager::isKeyPressed(sf::Keyboard::Key key) const {
    auto it = keyStates.find(key);
    return it != keyStates.end() && it->second;
}
