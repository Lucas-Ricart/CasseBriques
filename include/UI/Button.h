#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    std::function<void()> onClick;
    sf::Color normalColor;
    sf::Color hoverColor;
    bool isHovered;

public:
    Button(const sf::Vector2f& pos, const sf::Vector2f& size, 
           const std::string& label, sf::Font& font);
    
    void setCallback(std::function<void()> callback) { onClick = callback; }
    void handleMouseMove(const sf::Vector2f& mousePos);
    void handleClick(const sf::Vector2f& mousePos);
    void draw(sf::RenderWindow& window);
    
    bool contains(const sf::Vector2f& point) const;
};