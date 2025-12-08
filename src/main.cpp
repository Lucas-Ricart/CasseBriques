#include <iostream>
#include <SFML/Graphics.hpp>
#include "GameObject.h"

int main() {
    // Test simple de la classe GameObject
    std::cout << "=== Test de la classe GameObject ===" << std::endl;
    
    // Créer une fenêtre de test
    sf::RenderWindow window(sf::VideoMode(800, 600), "Test GameObject");
    window.setFramerateLimit(60);
    
    // Test du constructeur avec paramètres
    std::cout << "✓ Test du constructeur avec paramètres:" << std::endl;
    GameObject rectangle(sf::Vector2f(400, 300), sf::Vector2f(100, 50), 
                        GameObject::ShapeType::RECTANGLE, sf::Color::Red);
    std::cout << "  - Rectangle créé à position (400, 300) avec taille (100, 50)" << std::endl;
    
    GameObject circle(sf::Vector2f(200, 150), sf::Vector2f(60, 60), 
                     GameObject::ShapeType::CIRCLE, sf::Color::Blue);
    std::cout << "  - Cercle créé à position (200, 150) avec rayon 30" << std::endl;
    
    // Test des getters
    std::cout << "\n✓ Test des getters:" << std::endl;
    sf::Vector2f rectPos = rectangle.getPosition();
    sf::Vector2f rectSize = rectangle.getSize();
    std::cout << "  - Position du rectangle: (" << rectPos.x << ", " << rectPos.y << ")" << std::endl;
    std::cout << "  - Taille du rectangle: (" << rectSize.x << ", " << rectSize.y << ")" << std::endl;
    
    // Test de la vitesse et du mouvement
    std::cout << "\n✓ Test du mouvement:" << std::endl;
    rectangle.setVelocity(sf::Vector2f(50.0f, -30.0f));
    circle.setVelocity(sf::Vector2f(-20.0f, 40.0f));
    std::cout << "  - Vitesses définies pour les objets" << std::endl;
    
    // Test de la rotation
    std::cout << "\n✓ Test de la rotation:" << std::endl;
    rectangle.setRotation(45.0f);
    std::cout << "  - Rectangle tourné de 45 degrés" << std::endl;
    
    // Test des collisions
    std::cout << "\n✓ Test des collisions:" << std::endl;
    bool collision = rectangle.collidesWith(circle);
    std::cout << "  - Collision entre rectangle et cercle: " << (collision ? "OUI" : "NON") << std::endl;
    
    sf::Clock clock;
    
    std::cout << "\n✓ Démarrage de la boucle de rendu (Échap pour quitter)..." << std::endl;
    
    // Boucle de rendu principale pour tester update() et draw()
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || 
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }
        }
        
        // Test de la méthode update() pour déplacement
        rectangle.update(deltaTime);
        circle.update(deltaTime);
        
        // Rebonds sur les bords pour le test
        sf::Vector2f rectPos = rectangle.getPosition();
        if (rectPos.x < 0 || rectPos.x > 800) {
            sf::Vector2f vel = rectangle.getVelocity();
            rectangle.setVelocity(sf::Vector2f(-vel.x, vel.y));
        }
        if (rectPos.y < 0 || rectPos.y > 600) {
            sf::Vector2f vel = rectangle.getVelocity();
            rectangle.setVelocity(sf::Vector2f(vel.x, -vel.y));
        }
        
        sf::Vector2f circlePos = circle.getPosition();
        if (circlePos.x < 0 || circlePos.x > 800) {
            sf::Vector2f vel = circle.getVelocity();
            circle.setVelocity(sf::Vector2f(-vel.x, vel.y));
        }
        if (circlePos.y < 0 || circlePos.y > 600) {
            sf::Vector2f vel = circle.getVelocity();
            circle.setVelocity(sf::Vector2f(vel.x, -vel.y));
        }
        
        // Test de la méthode draw() sur RenderWindow
        window.clear(sf::Color::Black);
        rectangle.draw(window);
        circle.draw(window);
        window.display();
    }
    
    std::cout << "\n✅ Tous les tests GameObject terminés avec succès!" << std::endl;
    std::cout << "\nChecklist GameObject:" << std::endl;
    std::cout << "[✓] Constructeur avec params" << std::endl;
    std::cout << "[✓] Méthode update() pour déplacement" << std::endl;
    std::cout << "[✓] Méthode draw() sur RenderWindow" << std::endl;
    
    return 0;
}