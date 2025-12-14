#include "UI/NameEntryMenu.h"

NameEntryMenu::NameEntryMenu(sf::Font* f, const sf::Vector2f& pos) 
    : font(f), position(pos) {
    
    letters.resize(NAME_LENGTH, 'A');
    
    // Calculer position centrée
    float totalWidth = (NAME_LENGTH - 1) * LETTER_SPACING;
    float startX = position.x - totalWidth / 2;
    
    for (int i = 0; i < NAME_LENGTH; i++) {
        float x = startX + i * LETTER_SPACING;
        
        // Lettre JAUNE
        sf::Text letter;
        letter.setFont(*font);
        letter.setString("A");
        letter.setCharacterSize(48);
        letter.setFillColor(sf::Color::Yellow);
        letter.setPosition(x, position.y);
        letterTexts.push_back(letter);
        
        // Bouton haut - Triangle stylisé
        sf::RectangleShape upBtn(sf::Vector2f(40, 35));
        upBtn.setPosition(x - 5, position.y - 55);
        upBtn.setFillColor(sf::Color(80, 120, 180));
        upBtn.setOutlineColor(sf::Color::Cyan);
        upBtn.setOutlineThickness(2);
        upButtons.push_back(upBtn);
        
        // Flèche haut stylisée
        sf::ConvexShape upTri;
        upTri.setPointCount(3);
        upTri.setPoint(0, sf::Vector2f(20, 0));
        upTri.setPoint(1, sf::Vector2f(0, 30));
        upTri.setPoint(2, sf::Vector2f(40, 30));
        upTri.setFillColor(sf::Color::White);
        upTri.setPosition(x - 5, position.y - 52);
        upArrows.push_back(upTri);
        
        // Bouton bas - Triangle stylisé
        sf::RectangleShape downBtn(sf::Vector2f(40, 35));
        downBtn.setPosition(x - 5, position.y + 60);
        downBtn.setFillColor(sf::Color(80, 120, 180));
        downBtn.setOutlineColor(sf::Color::Cyan);
        downBtn.setOutlineThickness(2);
        downButtons.push_back(downBtn);
        
        // Flèche bas stylisée
        sf::ConvexShape downTri;
        downTri.setPointCount(3);
        downTri.setPoint(0, sf::Vector2f(0, 0));
        downTri.setPoint(1, sf::Vector2f(40, 0));
        downTri.setPoint(2, sf::Vector2f(20, 30));
        downTri.setFillColor(sf::Color::White);
        downTri.setPosition(x - 5, position.y + 65);
        downArrows.push_back(downTri);
    }
}

void NameEntryMenu::handleClick(const sf::Vector2f& mousePos) {
    for (int i = 0; i < NAME_LENGTH; i++) {
        // Bouton haut
        if (isPointInButton(mousePos, upButtons[i].getGlobalBounds())) {
            letters[i]++;
            if (letters[i] > 'Z') letters[i] = 'A';
            updateLetterDisplay();
        }
        
        // Bouton bas
        if (isPointInButton(mousePos, downButtons[i].getGlobalBounds())) {
            letters[i]--;
            if (letters[i] < 'A') letters[i] = 'Z';
            updateLetterDisplay();
        }
    }
}

std::string NameEntryMenu::getName() const {
    return std::string(letters.begin(), letters.end());
}

void NameEntryMenu::draw(sf::RenderWindow& window) {
    for (int i = 0; i < NAME_LENGTH; i++) {
        window.draw(upButtons[i]);
        window.draw(upArrows[i]);
        window.draw(letterTexts[i]);
        window.draw(downButtons[i]);
        window.draw(downArrows[i]);
    }
}

void NameEntryMenu::reset() {
    for (int i = 0; i < NAME_LENGTH; i++) {
        letters[i] = 'A';
    }
    updateLetterDisplay();
}

void NameEntryMenu::updateLetterDisplay() {
    for (int i = 0; i < NAME_LENGTH; i++) {
        letterTexts[i].setString(std::string(1, letters[i]));
    }
}

bool NameEntryMenu::isPointInButton(const sf::Vector2f& point, const sf::FloatRect& bounds) {
    return bounds.contains(point);
}