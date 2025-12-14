#include "Game/CasseBriquesGame.h"
#include "Core/CollisionDetector.h"
#include "Managers/AssetManager.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

CasseBriquesGame::CasseBriquesGame()
    : window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Casse-Briques", sf::Style::Close),
      state(GameState::Menu), score(0), lives(INITIAL_LIVES), currentLevel(1), 
      shieldActive(false), canonActive(false), canonShootTimer(0) {
    
    window.setFramerateLimit(120);
    window.setMouseCursorVisible(false);
    srand(time(nullptr));
    initialize();
}

void CasseBriquesGame::initialize() {
    inputManager = std::make_unique<InputManager>(&window);
    levelManager = std::make_unique<LevelManager>();
    particleSystem = std::make_unique<ParticleSystem>();
    highScoreManager = std::make_unique<HighScoreManager>();
    
    loadAssets();
    setupCallbacks();
    createMenuButtons();
    createPauseButtons();
    
    paddle = std::make_unique<Paddle>(
        sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50), 
        SCREEN_WIDTH
    );
    
    balls.push_back(std::make_unique<Ball>(
        sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 67),
        SCREEN_WIDTH, SCREEN_HEIGHT
    ));
    
    shield.setSize(sf::Vector2f(SCREEN_WIDTH, 10));
    shield.setPosition(0, SCREEN_HEIGHT - 30);
    shield.setFillColor(sf::Color(0, 255, 255, 150));
    
    AssetManager& assets = AssetManager::getInstance();
    sf::Font* font = assets.getFont("main");
    
    if (font) {
        setupTexts(font);
        setupNameEntryUI(font);
    }
}

void CasseBriquesGame::setupTexts(sf::Font* font) {
    textScore.setFont(*font);
    textLives.setFont(*font);
    textLevel.setFont(*font);
    textTitle.setFont(*font);
    textInstructions.setFont(*font);
    
    textScore.setCharacterSize(24);
    textLives.setCharacterSize(24);
    textLevel.setCharacterSize(24);
    textTitle.setCharacterSize(72);
    textInstructions.setCharacterSize(20);
    
    textScore.setFillColor(sf::Color::White);
    textLives.setFillColor(sf::Color::White);
    textLevel.setFillColor(sf::Color::White);
    textTitle.setFillColor(sf::Color::Cyan);
    textInstructions.setFillColor(sf::Color::White);
}

void CasseBriquesGame::setupNameEntryUI(sf::Font* font) {
    nameEntryMenu = std::make_unique<NameEntryMenu>(font, 
        sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 50));
    
    validateButton = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 + 180),
        sf::Vector2f(200, 50),
        "VALIDER",
        *font
    );
    validateButton->setCallback([this]() {
        std::string name = nameEntryMenu->getName();
        highScoreManager->addScore(name, score);
        state = GameState::HighScores;
    });
}

void CasseBriquesGame::loadAssets() {
    AssetManager& assets = AssetManager::getInstance();
    
    if (!assets.loadFont("main", "/System/Library/Fonts/Helvetica.ttc")) {
        if (!assets.loadFont("main", "C:/Windows/Fonts/arial.ttf")) {
            assets.loadFont("main", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
        }
    }
}

void CasseBriquesGame::createMenuButtons() {
    AssetManager& assets = AssetManager::getInstance();
    sf::Font* font = assets.getFont("main");
    if (!font) return;
    
    menuButtons.clear();
    
    auto playBtn = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, 300),
        sf::Vector2f(200, 60),
        "JOUER",
        *font
    );
    playBtn->setCallback([this]() { startGame(); });
    menuButtons.push_back(std::move(playBtn));
    
    auto scoreBtn = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, 380),
        sf::Vector2f(200, 60),
        "SCORES",
        *font
    );
    scoreBtn->setCallback([this]() { state = GameState::HighScores; });
    menuButtons.push_back(std::move(scoreBtn));
    
    auto quitBtn = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, 460),
        sf::Vector2f(200, 60),
        "QUITTER",
        *font
    );
    quitBtn->setCallback([this]() { window.close(); });
    menuButtons.push_back(std::move(quitBtn));
}

void CasseBriquesGame::createPauseButtons() {
    AssetManager& assets = AssetManager::getInstance();
    sf::Font* font = assets.getFont("main");
    if (!font) return;
    
    pauseButtons.clear();
    
    auto resumeBtn = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, 300),
        sf::Vector2f(200, 60),
        "REPRENDRE",
        *font
    );
    resumeBtn->setCallback([this]() { state = GameState::Playing; });
    pauseButtons.push_back(std::move(resumeBtn));
    
    auto menuBtn = std::make_unique<Button>(
        sf::Vector2f(SCREEN_WIDTH / 2 - 100, 380),
        sf::Vector2f(200, 60),
        "MENU",
        *font
    );
    menuBtn->setCallback([this]() { returnToMenu(); });
    pauseButtons.push_back(std::move(menuBtn));
}

void CasseBriquesGame::setupCallbacks() {
    inputManager->onKeyPressed(sf::Keyboard::Escape, [this]() {
        if (state == GameState::Playing) {
            state = GameState::Paused;
        } else if (state == GameState::Paused) {
            state = GameState::Playing;
        } else if (state == GameState::HighScores || state == GameState::EnterName) {
            returnToMenu();
        }
    });
}

void CasseBriquesGame::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.016f);
        
        handleEvents();
        update(dt);
        render();
    }
}

void CasseBriquesGame::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            handleMouseMove(mousePos);
        }
        
        if (event.type == sf::Event::MouseButtonPressed && 
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            handleMouseClick(mousePos);
        }
        
        inputManager->handleEvent(event);
    }
    inputManager->update();
}

void CasseBriquesGame::handleMouseMove(const sf::Vector2f& mousePos) {
    if (state == GameState::Menu) {
        for (auto& btn : menuButtons) {
            btn->handleMouseMove(mousePos);
        }
    } else if (state == GameState::Paused) {
        for (auto& btn : pauseButtons) {
            btn->handleMouseMove(mousePos);
        }
    } else if (state == GameState::EnterName) {
        if (validateButton) {
            validateButton->handleMouseMove(mousePos);
        }
    } else if (state == GameState::GameOver || state == GameState::Victory) {
        for (auto& btn : menuButtons) {
            btn->handleMouseMove(mousePos);
        }
    }
}

void CasseBriquesGame::handleMouseClick(const sf::Vector2f& mousePos) {
    if (state == GameState::Menu) {
        for (auto& btn : menuButtons) btn->handleClick(mousePos);
    }
    else if (state == GameState::Paused) {
        for (auto& btn : pauseButtons) btn->handleClick(mousePos);
    }
    else if (state == GameState::EnterName) {
        if (nameEntryMenu) nameEntryMenu->handleClick(mousePos);
        if (validateButton) validateButton->handleClick(mousePos);
    }
    else if (state == GameState::GameOver || state == GameState::Victory) {
        for (auto& btn : menuButtons) btn->handleClick(mousePos);
    }
    else if (state == GameState::HighScores) {
        returnToMenu();
    }
    else if (state == GameState::WaitingForLaunch) {
        // 🎯 Clic = lancer la balle
        for (auto& ball : balls) {
            if (ball && !ball->isLaunched()) {
                sf::Vector2f paddlePos = paddle->getPosition();
                sf::Vector2f mousePos = inputManager->getMousePosition();
                sf::Vector2f direction = mousePos - paddlePos;

                if (direction.y > -50.f)
                    direction.y = -200.f;

                ball->launch(direction);
            }
        }

        state = GameState::Playing;
    }
}

void CasseBriquesGame::update(float dt) {
    if (particleSystem) {
        particleSystem->update(dt);
        particleSystem->cleanup();
    }

    if (state == GameState::Playing) {
        updatePlaying(dt);
    } 
    else if (state == GameState::WaitingForLaunch) {
        // On peut mettre à jour la ligne de visée ici si nécessaire
        updatePaddle(dt); // Optionnel : si tu veux que le paddle bouge même avant le lancement
    }
}

void CasseBriquesGame::updatePlaying(float dt) {
    // Mise à jour des particules
    if (particleSystem) {
        particleSystem->update(dt);
        particleSystem->cleanup();
    }

    // Si on attend le clic pour lancer la balle, le paddle suit toujours la souris ou touches
    if (state == GameState::WaitingForLaunch) {
        updatePaddle(dt); // On peut bouger le paddle
        // Les balles suivent déjà le paddle dans updateBalls()
    } 
    else if (state == GameState::Playing) {
        updatePaddle(dt);
        updateCanon(dt);
        updateBalls(dt);
        updateBricks(dt);
        updatePowerUps(dt);
        updateActiveEffects(dt);
        checkCollisions();

        if (isLevelComplete()) {
            nextLevel();
        }
    }

}

void CasseBriquesGame::updatePaddle(float dt) {
    // ⛔ Paddle bloqué tant que la balle n'est pas lancée
    if (state != GameState::Playing)
        return;

    if (!paddle) return;

    if (inputManager->isKeyPressed(sf::Keyboard::Q) || 
        inputManager->isKeyPressed(sf::Keyboard::A) ||
        inputManager->isKeyPressed(sf::Keyboard::Left)) {
        paddle->moveLeft(dt);
    }
    if (inputManager->isKeyPressed(sf::Keyboard::D) || 
        inputManager->isKeyPressed(sf::Keyboard::Right)) {
        paddle->moveRight(dt);
    }

    paddle->update(dt);
}

void CasseBriquesGame::updateCanon(float dt) {
    if (!canonActive || !paddle) return;
    
    canonShootTimer -= dt;
    if (canonShootTimer <= 0) {
        canonShootTimer = 0.2f;
        
        sf::Vector2f paddlePos = paddle->getPosition();
        sf::Vector2f mousePos = inputManager->getMousePosition();
        sf::Vector2f direction = mousePos - paddlePos;
        
        auto canonBall = std::make_unique<Ball>(
            sf::Vector2f(paddlePos.x, paddlePos.y - 30),
            SCREEN_WIDTH, SCREEN_HEIGHT
        );
        canonBall->launch(direction);
        balls.push_back(std::move(canonBall));
    }
}

void CasseBriquesGame::updateBalls(float dt) {
    int ballsInPlay = 0;

    for (auto& ball : balls) {
        if (!ball) continue;

        if (ball->isLaunched() && ball->isActive()) {
            ball->update(dt);
            ballsInPlay++;
        }
    }

    // 🎯 Toutes les balles perdues
    if (ballsInPlay == 0 && state == GameState::Playing) {
        loseLife();

        // 🔥 SI GAME OVER → ON NE FAIT RIEN D’AUTRE
        if (state == GameState::GameOver)
            return;

        // ✅ RESET NORMAL (vie restante)
        activeEffects.clear();
        shieldActive = false;
        canonActive = false;
        powerups.clear();

        if (paddle) {
            paddle->resetSize();
            paddle->setPosition(
                sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50)
            );
        }

        balls.clear();
        balls.push_back(std::make_unique<Ball>(
            sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 67),
            SCREEN_WIDTH, SCREEN_HEIGHT
        ));

        state = GameState::WaitingForLaunch;
    }
}

void CasseBriquesGame::updateBricks(float dt) {
    for (auto& brick : bricks) {
        if (brick) brick->update(dt);
    }
}

void CasseBriquesGame::checkCollisions() {
    /* ===============================
       COLLISIONS BALLES
       =============================== */
    for (auto& ball : balls) {
        if (!ball || !ball->isLaunched() || !ball->isActive())
            continue;

        /* ---------- Paddle ---------- */
        if (paddle && CollisionDetector::checkCollision(*ball, *paddle)) {
            if (ball->getVelocity().y > 0.f) {
                ball->bounceOffPaddle(
                    paddle->getPosition(),
                    paddle->getSize().x
                );

                if (particleSystem) {
                    particleSystem->addSparks(
                        ball->getPosition(),
                        sf::Vector2f(0.f, -1.f),
                        5
                    );
                }
            }
        }

        /* ---------- Shield ---------- */
        if (shieldActive) {
            sf::Vector2f ballPos = ball->getPosition();
            float radius = ball->getSize().x / 2.f;

            sf::FloatRect shieldBounds(
                shield.getPosition().x,
                shield.getPosition().y,
                shield.getSize().x,
                shield.getSize().y
            );

            sf::FloatRect ballBounds(
                ballPos.x - radius,
                ballPos.y - radius,
                radius * 2.f,
                radius * 2.f
            );

            if (shieldBounds.intersects(ballBounds) && ball->getVelocity().y > 0.f) {
                ball->bounceVertical();
                ball->setPosition(
                    sf::Vector2f(ballPos.x, shieldBounds.top - radius - 1.f)
                );
            }
        }

        /* ---------- Bricks ---------- */
        Brick* hitBrick = nullptr;
        sf::Vector2f hitNormal(0.f, 0.f);
        float minOverlap = std::numeric_limits<float>::max();

        for (auto& brick : bricks) {
            if (!brick || brick->isDestroyed())
                continue;

            sf::Vector2f brickPos = brick->getPosition();
            sf::Vector2f brickSize = brick->getSize();
            sf::Vector2f ballPos = ball->getPosition();
            float radius = ball->getSize().x / 2.f;

            float dx = ballPos.x - brickPos.x;
            float px = (brickSize.x / 2.f + radius) - std::abs(dx);
            if (px <= 0.f) continue;

            float dy = ballPos.y - brickPos.y;
            float py = (brickSize.y / 2.f + radius) - std::abs(dy);
            if (py <= 0.f) continue;

            // Collision la plus proche
            if (px < minOverlap || py < minOverlap) {
                minOverlap = std::min(px, py);
                hitBrick = brick.get();

                if (px < py)
                    hitNormal = sf::Vector2f((dx > 0.f) ? 1.f : -1.f, 0.f);
                else
                    hitNormal = sf::Vector2f(0.f, (dy > 0.f) ? 1.f : -1.f);
            }
        }

        // 👉 Une seule collision brique par balle
        if (hitBrick) {
            ball->bounce(hitNormal);

            hitBrick->takeDamage(1);

            if (particleSystem) {
                particleSystem->addSparks(ball->getPosition(), hitNormal, 4);
            }

            if (hitBrick->isDestroyed()) {
                if (particleSystem) {
                    particleSystem->addExplosion(
                        hitBrick->getPosition(),
                        15,
                        sf::Color::Yellow
                    );
                }

                addScore(10);

                if (rand() % 100 < 30) {
                    spawnPowerUp(hitBrick->getPosition());
                }
            }
        }
    }

    /* ===============================
       COLLISIONS POWERUPS
       =============================== */
    for (auto& powerup : powerups) {
        if (!powerup || !powerup->isActive())
            continue;

        if (paddle && CollisionDetector::checkCollision(*powerup, *paddle)) {
            activatePowerUp(powerup->getType());
            powerup->setActive(false);
        }
    }
}

void CasseBriquesGame::updatePowerUps(float dt) {
    for (auto& powerup : powerups) {
        if (powerup && powerup->isActive()) {
            powerup->update(dt);
        }
    }
    
    powerups.erase(
        std::remove_if(powerups.begin(), powerups.end(),
            [](const std::unique_ptr<PowerUp>& p) {
                return !p || !p->isActive();
            }),
        powerups.end()
    );
}

void CasseBriquesGame::updateActiveEffects(float dt) {
    std::vector<PowerUpType> toRemove;
    
    for (auto& [type, effect] : activeEffects) {
        effect.timer -= dt;
        if (effect.timer <= 0) {
            toRemove.push_back(type);
        }
    }
    
    for (auto type : toRemove) {
        deactivateEffect(type);
        activeEffects.erase(type);
    }
}

void CasseBriquesGame::spawnPowerUp(const sf::Vector2f& pos) {
    int random = rand() % 100;
    PowerUpType type;
    
    if (random < 20) type = PowerUpType::MultiBall;
    else if (random < 40) type = PowerUpType::ExpandPaddle;
    else if (random < 50) type = PowerUpType::ShrinkPaddle;
    else if (random < 65) type = PowerUpType::SlowBall;
    else if (random < 75) type = PowerUpType::FastBall;
    else if (random < 90) type = PowerUpType::Shield;
    else type = PowerUpType::Canon;
    
    powerups.push_back(std::make_unique<PowerUp>(pos, type));
}

void CasseBriquesGame::activatePowerUp(PowerUpType type) {
    switch (type) {
        case PowerUpType::MultiBall: {
                if (paddle) {
                    sf::Vector2f paddlePos = paddle->getPosition();

                    const float anglesDeg[3] = { -90.f, -125.f, -55.f }; // centre, gauche, droite

                    for (float angleDeg : anglesDeg) {
                        float angleRad = angleDeg * 3.14159f / 180.f;

                        sf::Vector2f dir(
                            std::cos(angleRad),
                            std::sin(angleRad)
                        );

                        auto newBall = std::make_unique<Ball>(
                            sf::Vector2f(paddlePos.x, paddlePos.y - 30),
                            SCREEN_WIDTH, SCREEN_HEIGHT
                        );

                        newBall->launch(dir);
                        balls.push_back(std::move(newBall));
                    }
                }
                break;
            }
        
        case PowerUpType::ExpandPaddle:
            if (paddle) {
                if (activeEffects.count(PowerUpType::ShrinkPaddle)) {
                    deactivateEffect(PowerUpType::ShrinkPaddle);
                    activeEffects.erase(PowerUpType::ShrinkPaddle);
                }
                paddle->expand();
                activeEffects[type] = {15.0f, 0};
            }
            break;
            
        case PowerUpType::ShrinkPaddle:
            if (paddle) {
                if (activeEffects.count(PowerUpType::ExpandPaddle)) {
                    deactivateEffect(PowerUpType::ExpandPaddle);
                    activeEffects.erase(PowerUpType::ExpandPaddle);
                }
                paddle->shrink();
                activeEffects[type] = {10.0f, 0};
            }
            break;
            
        case PowerUpType::SlowBall:
            for (auto& ball : balls) {
                if (ball && ball->isLaunched()) {
                    ball->setSpeed(250.0f);
                }
            }
            activeEffects[type] = {12.0f, 0};
            break;
            
        case PowerUpType::FastBall:
            for (auto& ball : balls) {
                if (ball && ball->isLaunched()) {
                    ball->setSpeed(500.0f);
                }
            }
            activeEffects[type] = {8.0f, 0};
            break;
            
        case PowerUpType::Shield:
            shieldActive = true;
            activeEffects[type] = {10.0f, 0};
            break;
            
        case PowerUpType::Canon:
            canonActive = true;
            canonShootTimer = 0;
            activeEffects[type] = {3.0f, 0};
            break;
    }
}

void CasseBriquesGame::deactivateEffect(PowerUpType type) {
    switch (type) {
        case PowerUpType::ExpandPaddle:
        case PowerUpType::ShrinkPaddle:
            if (paddle) paddle->resetSize();
            break;
            
        case PowerUpType::SlowBall:
        case PowerUpType::FastBall:
            for (auto& ball : balls) {
                if (ball && ball->isLaunched()) {
                    ball->setSpeed(350.0f);
                }
            }
            break;
            
        case PowerUpType::Shield:
            shieldActive = false;
            break;
            
        case PowerUpType::Canon:
            canonActive = false;
            break;
            
        default:
            break;
    }
}

bool CasseBriquesGame::isLevelComplete() {
    for (const auto& brick : bricks) {
        if (brick && !brick->isDestroyed() && brick->getType() != BrickType::Indestructible) {
            return false;
        }
    }
    return true;
}

void CasseBriquesGame::startGame() {
    state = GameState::WaitingForLaunch;
    score = 0;
    lives = INITIAL_LIVES;
    currentLevel = 1;
    levelManager->reset();
    activeEffects.clear();
    shieldActive = false;
    canonActive = false;
    canonShootTimer = 0;
    resetLevel();
}

void CasseBriquesGame::nextLevel() {
    currentLevel++;
    levelManager->nextLevel();
    activeEffects.clear();
    shieldActive = false;
    canonActive = false;
    
    if (currentLevel > 5) {
        state = GameState::Victory;
        checkHighScore();
    } else {
        resetLevel();
    }
}

void CasseBriquesGame::resetLevel() {
    // Chemin du fichier correspondant au niveau
    std::string levelFile = "assets/levels/level" + std::to_string(currentLevel) + ".txt";

    // Essayer de charger depuis le fichier ; fallback sur aléatoire
    bricks = levelManager->loadFromFile(levelFile, SCREEN_WIDTH);
    powerups.clear();
    
    if (paddle) {
        paddle->resetSize();
        paddle->setPosition(sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50));
    }
    
    balls.clear();
    balls.push_back(std::make_unique<Ball>(
        sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 67),
        SCREEN_WIDTH, SCREEN_HEIGHT
    ));
}

void CasseBriquesGame::loseLife() {
    lives--;

    if (lives <= 0) {
        state = GameState::GameOver;
        return;
    }

    // S’il reste des vies
    state = GameState::WaitingForLaunch;
}

void CasseBriquesGame::addScore(int points) {
    score += points;
}

void CasseBriquesGame::launchBall() {
    if (paddle) {
        sf::Vector2f paddlePos = paddle->getPosition();
        sf::Vector2f mousePos = inputManager->getMousePosition();
        sf::Vector2f direction = mousePos - paddlePos;
        
        if (direction.y > -50.0f) {
            direction.y = -200.0f;
        }
        
        for (auto& ball : balls) {
            if (ball && !ball->isLaunched()) {
                ball->launch(direction);
            }
        }
    }
}

void CasseBriquesGame::checkHighScore() {
    if (highScoreManager && highScoreManager->isHighScore(score)) {
        state = GameState::EnterName;
        if (nameEntryMenu) {
            nameEntryMenu->reset();
        }
    }
}

void CasseBriquesGame::returnToMenu() {
    state = GameState::Menu;
    score = 0;
    lives = INITIAL_LIVES;
    currentLevel = 1;
    activeEffects.clear();
    shieldActive = false;
    canonActive = false;
}

void CasseBriquesGame::render() {
    window.clear(sf::Color(20, 20, 40));

    switch (state) {
        case GameState::Menu:
            drawMenu();
            break;

        case GameState::WaitingForLaunch:
            drawPlaying(); // même rendu que Playing
            break;

        case GameState::Playing:
            drawPlaying();
            break;

        case GameState::Paused:
            drawPlaying();
            drawPaused();
            break;

        case GameState::GameOver:
        case GameState::Victory:
            drawGameOver();
            break;

        case GameState::HighScores:
            drawHighScores();
            break;

        case GameState::EnterName:
            drawEnterName();
            break;
    }

    drawCustomCursor();
    window.display();
}

void CasseBriquesGame::drawCustomCursor() {
    sf::Vector2f mousePos = inputManager->getMousePosition();
    sf::CircleShape cursor(8);
    cursor.setPosition(mousePos);
    cursor.setOrigin(8, 8);
    cursor.setFillColor(sf::Color(255, 255, 0, 150));
    cursor.setOutlineColor(sf::Color::White);
    cursor.setOutlineThickness(2);
    window.draw(cursor);
}

void CasseBriquesGame::drawMenu() {
    textTitle.setString("CASSE-BRIQUES");
    centerText(textTitle, 150);
    window.draw(textTitle);
    
    for (auto& btn : menuButtons) {
        btn->draw(window);
    }
}

void CasseBriquesGame::drawPlaying() {
    // Briques
    for (const auto& brick : bricks) {
        if (brick && !brick->isDestroyed()) {
            brick->draw(window);
        }
    }
    
    // Paddle
    if (paddle) paddle->draw(window);
    
    // Bouclier
    if (shieldActive) {
        window.draw(shield);
    }
    
    // ⬅️ Ligne de visée SEULEMENT si c'est la dernière balle non lancée
    bool showAimLine = shouldShowAimLine();
    
    if ((paddle && showAimLine) || canonActive) {
        drawAimLine();
    }
    
    // Balles
    for (const auto& ball : balls) {
        if (ball) ball->draw(window);
    }
    
    // PowerUps
    for (const auto& powerup : powerups) {
        if (powerup && powerup->isActive()) {
            powerup->draw(window);
        }
    }
    
    // Particules
    if (particleSystem) particleSystem->draw(window);
    
    drawUI();
}

bool CasseBriquesGame::shouldShowAimLine() {
    // Compter les balles actives et non lancées
    int activeBalls = 0;
    int notLaunchedBalls = 0;
    
    for (auto& ball : balls) {
        if (ball && ball->isActive()) {
            activeBalls++;
            if (!ball->isLaunched()) {
                notLaunchedBalls++;
            }
        }
    }
    
    // Afficher la ligne SEULEMENT si c'est la dernière balle ET qu'elle n'est pas lancée
    return (activeBalls == 1 && notLaunchedBalls == 1);
}

void CasseBriquesGame::drawAimLine() {
    if (!paddle) return;
    
    sf::Vector2f paddlePos = paddle->getPosition();
    sf::Vector2f mousePos = inputManager->getMousePosition();
    sf::Vector2f dir = mousePos - paddlePos;
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    int steps = static_cast<int>(len / 15);
    
    sf::Color lineColor = canonActive ? sf::Color(255, 128, 0, 150) : sf::Color(255, 255, 255, 120);
    
    for (int i = 0; i < steps; i += 2) {
        float t1 = static_cast<float>(i) / steps;
        float t2 = static_cast<float>(i + 1) / steps;
        
        sf::Vertex line[] = {
            sf::Vertex(paddlePos + dir * t1, lineColor),
            sf::Vertex(paddlePos + dir * t2, lineColor)
        };
        window.draw(line, 2, sf::Lines);
    }
}

void CasseBriquesGame::drawPaused() {
    sf::RectangleShape overlay(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(overlay);
    
    sf::Text pauseTitle;
    pauseTitle.setFont(*AssetManager::getInstance().getFont("main"));
    pauseTitle.setString("PAUSE");
    pauseTitle.setCharacterSize(72);
    pauseTitle.setFillColor(sf::Color::Yellow);
    centerText(pauseTitle, 200);
    window.draw(pauseTitle);
    
    for (auto& btn : pauseButtons) {
        btn->draw(window);
    }
}

void CasseBriquesGame::drawGameOver() {
    sf::Text message;
    message.setFont(*AssetManager::getInstance().getFont("main"));
    
    if (state == GameState::Victory) {
        message.setString("VICTOIRE!");
        message.setFillColor(sf::Color::Green);
    } else {
        message.setString("GAME OVER");
        message.setFillColor(sf::Color::Red);
    }
    
    message.setCharacterSize(72);
    centerText(message, 150);
    window.draw(message);
    
    sf::Text scoreText;
    scoreText.setFont(*AssetManager::getInstance().getFont("main"));
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setCharacterSize(48);
    scoreText.setFillColor(sf::Color::White);
    centerText(scoreText, 250);
    window.draw(scoreText);
    
    for (auto& btn : menuButtons) {
        btn->draw(window);
    }
}

void CasseBriquesGame::drawHighScores() {
    textTitle.setString("MEILLEURS SCORES");
    textTitle.setCharacterSize(48);
    centerText(textTitle, 80);
    window.draw(textTitle);
    
    if (highScoreManager) {
        const auto& scores = highScoreManager->getScores();
        
        for (size_t i = 0; i < scores.size(); i++) {
            sf::Text scoreText;
            scoreText.setFont(*AssetManager::getInstance().getFont("main"));
            
            std::string line = std::to_string(i + 1) + ". " + 
                              scores[i].name + " - " + 
                              std::to_string(scores[i].score);
            
            scoreText.setString(line);
            scoreText.setCharacterSize(32);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(250, 150 + i * 50);
            window.draw(scoreText);
        }
    }
    
    sf::Text backText;
    backText.setFont(*AssetManager::getInstance().getFont("main"));
    backText.setString("Cliquez pour revenir au menu");
    backText.setCharacterSize(24);
    backText.setFillColor(sf::Color::Cyan);
    centerText(backText, 700);
    window.draw(backText);
}

void CasseBriquesGame::drawEnterName() {
    textTitle.setString("NOUVEAU RECORD!");
    textTitle.setCharacterSize(48);
    centerText(textTitle, 100);
    window.draw(textTitle);
    
    sf::Text scoreText;
    scoreText.setFont(*AssetManager::getInstance().getFont("main"));
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setCharacterSize(36);
    scoreText.setFillColor(sf::Color::Yellow);
    centerText(scoreText, 180);
    window.draw(scoreText);
    
    sf::Text enterText;
    enterText.setFont(*AssetManager::getInstance().getFont("main"));
    enterText.setString("Entrez votre nom:");
    enterText.setCharacterSize(28);
    enterText.setFillColor(sf::Color::White);
    centerText(enterText, 260);
    window.draw(enterText);
    
    if (nameEntryMenu) {
        nameEntryMenu->draw(window);
    }
    
    if (validateButton) {
        validateButton->draw(window);
    }
}

void CasseBriquesGame::drawUI() {
    textScore.setString("Score: " + std::to_string(score));
    textScore.setPosition(10, 10);
    window.draw(textScore);
    
    textLives.setString("Vies: " + std::to_string(lives));
    textLives.setPosition(200, 10);
    window.draw(textLives);
    
    textLevel.setString("Niveau: " + std::to_string(currentLevel));
    textLevel.setPosition(400, 10);
    window.draw(textLevel);
}

void CasseBriquesGame::centerText(sf::Text& text, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
    text.setPosition(SCREEN_WIDTH / 2, y);
}
