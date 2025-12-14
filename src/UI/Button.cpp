#include "UI/Button.h"

Button::Button(const sf::Vector2f& pos, const sf::Vector2f& size, 
               const std::string& label, sf::Font& font)
    : normalColor(70, 70, 100), hoverColor(100, 100, 150), isHovered(false) {
    
    shape.setSize(size);
    shape.setPosition(pos);
    shape.setFillColor(normalColor);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2);
    
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(32);
    text.setFillColor(sf::Color::White);
    
    // Centrer le texte
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.left + textBounds.width / 2.0f,
                   textBounds.top + textBounds.height / 2.0f);
    text.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f);
}

void Button::handleMouseMove(const sf::Vector2f& mousePos) {
    isHovered = contains(mousePos);
    shape.setFillColor(isHovered ? hoverColor : normalColor);
}

void Button::handleClick(const sf::Vector2f& mousePos) {
    if (contains(mousePos) && onClick) {
        onClick();
    }
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

bool Button::contains(const sf::Vector2f& point) const {
    return shape.getGlobalBounds().contains(point);
}