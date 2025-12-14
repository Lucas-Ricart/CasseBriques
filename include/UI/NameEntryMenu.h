#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class NameEntryMenu {
private:
    std::vector<char> letters;
    std::vector<sf::Text> letterTexts;
    std::vector<sf::RectangleShape> upButtons;
    std::vector<sf::RectangleShape> downButtons;
    std::vector<sf::ConvexShape> upArrows;
    std::vector<sf::ConvexShape> downArrows;
    
    sf::Font* font;
    sf::Vector2f position;
    static constexpr int NAME_LENGTH = 6;
    static constexpr float LETTER_SPACING = 60.0f;
    static constexpr float BUTTON_SIZE = 30.0f;

public:
    NameEntryMenu(sf::Font* f, const sf::Vector2f& pos);
    
    void handleClick(const sf::Vector2f& mousePos);
    std::string getName() const;
    void draw(sf::RenderWindow& window);
    void reset();

private:
    void updateLetterDisplay();
    bool isPointInButton(const sf::Vector2f& point, const sf::FloatRect& bounds);
};