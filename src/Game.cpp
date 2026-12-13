#include "Game.h"

#include <cmath>
#include <cstdio>
#include <string>

namespace {

// Player size.
constexpr float kPlayerW = 36.f;
constexpr float kPlayerH = 48.f;
constexpr float kStarSize = 28.f;
constexpr float kEnemySize = 40.f;

// Font locations tried in order. The game runs without a font too
// (shapes and gameplay still work), the HUD text is simply skipped.
const char* kFontPaths[] = {
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
    "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
    "/usr/share/fonts/TTF/DejaVuSans.ttf",
};

sf::Color platformColor() { return sf::Color(90, 140, 90); }
sf::Color groundColor() { return sf::Color(70, 110, 70); }

}  // namespace

Game::Game()
    : window_(sf::VideoMode(kWindowWidth, kWindowHeight),
              "Star Jump - Qafzat al-Nujoom") {
    window_.setFramerateLimit(60);

    for (const char* path : kFontPaths) {
        if (font_.loadFromFile(path)) {
            hasFont_ = true;
            break;
        }
    }

    loadLevel(0);
}

void Game::run() {
    sf::Clock clock;
    while (window_.isOpen()) {
        const float dt = std::min(clock.restart().asSeconds(), 0.05f);
        processEvents();
        if (state_ == State::Playing) {
            update(dt);
        }
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape ||
                event.key.code == sf::Keyboard::P) {
                if (state_ == State::Playing) {
                    state_ = State::Paused;
                } else if (state_ == State::Paused) {
                    state_ = State::Playing;
                }
            }
            if (event.key.code == sf::Keyboard::Enter) {
                if (state_ == State::Menu || state_ == State::GameOver) {
                    score_ = 0;
                    hearts_ = 3;
                    elapsed_ = 0.f;
                    loadLevel(0);
                    state_ = State::Playing;
                } else if (state_ == State::LevelComplete) {
                    if (levelIndex_ + 1 >= kLevelCount) {
                        state_ = State::Victory;
                    } else {
                        loadLevel(levelIndex_ + 1);
                        state_ = State::Playing;
                    }
                } else if (state_ == State::Victory) {
                    score_ = 0;
                    hearts_ = 3;
                    elapsed_ = 0.f;
                    loadLevel(0);
                    state_ = State::Playing;
                }
            }
            if (event.key.code == sf::Keyboard::R &&
                (state_ == State::GameOver || state_ == State::Playing)) {
                hearts_ = 3;
                loadLevel(levelIndex_);
                if (state_ == State::GameOver) {
                    state_ = State::Playing;
                }
            }
        }
    }
}

void Game::loadLevel(int index) {
    levelIndex_ = index;
    level_ = buildLevel(index);
    starsCollected_ = 0;
    resetPlayer();
}

void Game::resetPlayer() {
    playerPos_ = level_.spawn;
    playerVel_ = {0.f, 0.f};
    onGround_ = false;
    jumpsUsed_ = 0;
    invulnerableTimer_ = 0.f;
}

void Game::loseHeart() {
    if (invulnerableTimer_ > 0.f) {
        return;  // already protected from this hit
    }
    hearts_ -= 1;
    invulnerableTimer_ = 1.5f;
    if (hearts_ <= 0) {
        hearts_ = 0;
        state_ = State::GameOver;
    } else {
        resetPlayer();
    }
}

bool Game::rectsOverlap(const sf::FloatRect& a, const sf::FloatRect& b) const {
    return a.intersects(b);
}

void Game::update(float dt) {
    elapsed_ += dt;
    if (invulnerableTimer_ > 0.f) {
        invulnerableTimer_ -= dt;
    }
    blinkTimer_ += dt;

    // --- Moving platforms -------------------------------------------------
    for (auto& plat : level_.platforms) {
        if (!plat.moving) {
            continue;
        }
        const float oldX = plat.x;
        plat.x = plat.baseX +
                 plat.moveRange * 0.5f * (1.f + std::sin(elapsed_ * 1.1f));
        const float dx = plat.x - oldX;
        // Carry the player if they are standing on this platform.
        sf::FloatRect playerRect(playerPos_.x, playerPos_.y, kPlayerW, kPlayerH);
        sf::FloatRect platRect(oldX, plat.y, plat.w, plat.h);
        if (onGround_ && std::abs((playerRect.top + playerRect.height) -
                                  platRect.top) < 4.f &&
            playerRect.intersects(platRect)) {
            playerPos_.x += dx;
        }
    }

    // --- Enemies patrol ----------------------------------------------------
    for (auto& enemy : level_.enemies) {
        enemy.x += enemy.speed * enemy.direction * dt;
        if (enemy.x < enemy.minX) {
            enemy.x = enemy.minX;
            enemy.direction = 1;
        } else if (enemy.x > enemy.maxX) {
            enemy.x = enemy.maxX;
            enemy.direction = -1;
        }
    }

    // --- Player input -------------------------------------------------------
    float moveDir = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        moveDir -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        moveDir += 1.f;
    }
    playerVel_.x = moveDir * kMoveSpeed;

    const bool jumpHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                          sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
                          sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
    if (jumpHeld && !jumpPressed_) {
        // Double jump: one jump from the ground, one more mid-air.
        if (jumpsUsed_ < 2) {
            playerVel_.y = kJumpVelocity;
            jumpsUsed_ += 1;
            onGround_ = false;
        }
    }
    jumpPressed_ = jumpHeld;

    // --- Physics ------------------------------------------------------------
    playerVel_.y += kGravity * dt;
    const sf::Vector2f previousPos = playerPos_;
    playerPos_ += playerVel_ * dt;

    // Keep the player inside the window horizontally.
    if (playerPos_.x < 0.f) {
        playerPos_.x = 0.f;
    }
    if (playerPos_.x > kWindowWidth - kPlayerW) {
        playerPos_.x = kWindowWidth - kPlayerW;
    }

    // Platform collision: land on top when falling onto a platform.
    onGround_ = false;
    sf::FloatRect playerRect(playerPos_.x, playerPos_.y, kPlayerW, kPlayerH);
    for (const auto& plat : level_.platforms) {
        sf::FloatRect platRect(plat.x, plat.y, plat.w, plat.h);
        if (!playerRect.intersects(platRect)) {
            continue;
        }
        const float prevBottom = previousPos.y + kPlayerH;
        if (playerVel_.y >= 0.f && prevBottom <= platRect.top + 12.f) {
            playerPos_.y = platRect.top - kPlayerH;
            playerVel_.y = 0.f;
            onGround_ = true;
            jumpsUsed_ = 0;
            playerRect.top = playerPos_.y;
        }
    }

    // Fell into a pit.
    if (playerPos_.y > kWindowHeight + 40.f) {
        loseHeart();
        return;
    }

    // --- Stars --------------------------------------------------------------
    for (auto& star : level_.stars) {
        if (star.collected) {
            continue;
        }
        sf::FloatRect starRect(star.x, star.y, kStarSize, kStarSize);
        if (playerRect.intersects(starRect)) {
            star.collected = true;
            starsCollected_ += 1;
            score_ += kPointsPerStar;
        }
    }

    // --- Enemies ------------------------------------------------------------
    for (const auto& enemy : level_.enemies) {
        sf::FloatRect enemyRect(enemy.x, enemy.y, kEnemySize, kEnemySize);
        if (playerRect.intersects(enemyRect)) {
            loseHeart();
            return;
        }
    }

    // --- Portal -------------------------------------------------------------
    const bool portalOpen = starsCollected_ >= kStarsPerLevel;
    if (portalOpen) {
        sf::FloatRect portalRect(level_.portal.x, level_.portal.y, 56.f, 72.f);
        if (playerRect.intersects(portalRect)) {
            if (levelIndex_ + 1 >= kLevelCount) {
                state_ = State::Victory;
            } else {
                state_ = State::LevelComplete;
            }
        }
    }
}

std::string Game::formatTime(float seconds) const {
    const int total = static_cast<int>(seconds);
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%02d:%02d", total / 60, total % 60);
    return std::string(buffer);
}

void Game::drawCenteredText(const std::string& text, float y, unsigned int size,
                            sf::Color color) {
    if (!hasFont_) {
        return;
    }
    sf::Text label(text, font_, size);
    label.setFillColor(color);
    const sf::FloatRect bounds = label.getLocalBounds();
    label.setPosition((kWindowWidth - bounds.width) / 2.f - bounds.left, y);
    window_.draw(label);
}

void Game::drawHud() {
    if (!hasFont_) {
        return;
    }
    sf::Text hud("", font_, 20);
    hud.setFillColor(sf::Color::White);
    hud.setPosition(12.f, 8.f);
    hud.setString("Score: " + std::to_string(score_) +
                  "   Stars: " + std::to_string(starsCollected_) + "/" +
                  std::to_string(kStarsPerLevel) +
                  "   Hearts: " + std::to_string(hearts_) +
                  "   Level: " + std::to_string(levelIndex_ + 1) + "/" +
                  std::to_string(kLevelCount) +
                  "   Time: " + formatTime(elapsed_));
    window_.draw(hud);
}

void Game::drawPlayer() {
    // Blink while invulnerable so the player can see the protection.
    if (invulnerableTimer_ > 0.f &&
        static_cast<int>(blinkTimer_ * 10.f) % 2 == 0) {
        return;
    }
    sf::RectangleShape body(sf::Vector2f(kPlayerW, kPlayerH));
    body.setPosition(playerPos_);
    body.setFillColor(sf::Color(255, 200, 40));  // golden hero
    body.setOutlineThickness(2.f);
    body.setOutlineColor(sf::Color::Black);
    window_.draw(body);

    sf::CircleShape eye(4.f);
    eye.setFillColor(sf::Color::Black);
    eye.setPosition(playerPos_.x + 22.f, playerPos_.y + 12.f);
    window_.draw(eye);
}

void Game::drawPortal() {
    const bool open = starsCollected_ >= kStarsPerLevel;
    sf::RectangleShape portal(sf::Vector2f(56.f, 72.f));
    portal.setPosition(level_.portal);
    portal.setFillColor(open ? sf::Color(80, 220, 120) : sf::Color(120, 120, 140));
    portal.setOutlineThickness(3.f);
    portal.setOutlineColor(open ? sf::Color::Green : sf::Color(60, 60, 80));
    window_.draw(portal);

    if (!open && hasFont_) {
        sf::Text label(std::to_string(kStarsPerLevel - starsCollected_), font_, 18);
        label.setFillColor(sf::Color::White);
        label.setPosition(level_.portal.x + 22.f, level_.portal.y + 24.f);
        window_.draw(label);
    }
}

void Game::drawWorld() {
    // Sky.
    window_.clear(sf::Color(30, 40, 80));

    for (const auto& plat : level_.platforms) {
        sf::RectangleShape shape(sf::Vector2f(plat.w, plat.h));
        shape.setPosition(plat.x, plat.y);
        shape.setFillColor(plat.moving ? sf::Color(180, 120, 220)
                                       : (plat.h > 30.f ? groundColor()
                                                        : platformColor()));
        shape.setOutlineThickness(1.f);
        shape.setOutlineColor(sf::Color(20, 30, 20));
        window_.draw(shape);
    }

    // Stars.
    for (const auto& star : level_.stars) {
        if (star.collected) {
            continue;
        }
        sf::CircleShape shape(12.f, 5);  // 5-point star approximation
        shape.setPosition(star.x, star.y);
        shape.setFillColor(sf::Color(255, 230, 80));
        shape.setOutlineThickness(1.f);
        shape.setOutlineColor(sf::Color(200, 150, 0));
        window_.draw(shape);
    }

    // Spiky enemies: dark red blocks with white spikes (triangles).
    for (const auto& enemy : level_.enemies) {
        sf::RectangleShape body(sf::Vector2f(kEnemySize, kEnemySize));
        body.setPosition(enemy.x, enemy.y);
        body.setFillColor(sf::Color(200, 40, 50));
        window_.draw(body);
        for (int i = 0; i < 3; ++i) {
            sf::ConvexShape spike;
            spike.setPointCount(3);
            const float sx = enemy.x + 4.f + i * 13.f;
            spike.setPoint(0, sf::Vector2f(sx, enemy.y));
            spike.setPoint(1, sf::Vector2f(sx + 11.f, enemy.y));
            spike.setPoint(2, sf::Vector2f(sx + 5.5f, enemy.y - 12.f));
            spike.setFillColor(sf::Color::White);
            window_.draw(spike);
        }
    }

    drawPortal();
    drawPlayer();
    drawHud();
}

void Game::render() {
    switch (state_) {
        case State::Menu:
            window_.clear(sf::Color(30, 40, 80));
            drawCenteredText("STAR JUMP", 120.f, 56, sf::Color(255, 220, 80));
            drawCenteredText("Qafzat al-Nujoom", 190.f, 26, sf::Color::White);
            drawCenteredText("Collect all 5 stars to open the portal.", 260.f, 22,
                             sf::Color::White);
            drawCenteredText("Avoid spikes and pits. You have 3 hearts.", 295.f, 22,
                             sf::Color::White);
            drawCenteredText("Move: Arrows / A D    Jump: Space (x2 for double jump)",
                             350.f, 20, sf::Color(180, 200, 255));
            drawCenteredText("Pause: P    Press Enter to play", 410.f, 24,
                             sf::Color(255, 220, 80));
            break;

        case State::Playing:
        case State::Paused:
            drawWorld();
            if (state_ == State::Paused) {
                drawCenteredText("PAUSED", 240.f, 48, sf::Color::White);
                drawCenteredText("Press P to resume", 310.f, 22, sf::Color::White);
            }
            break;

        case State::LevelComplete:
            drawWorld();
            drawCenteredText("LEVEL COMPLETE!", 200.f, 48, sf::Color(120, 255, 140));
            drawCenteredText("Score: " + std::to_string(score_), 270.f, 26,
                             sf::Color::White);
            drawCenteredText("Press Enter for the next level", 330.f, 22,
                             sf::Color::White);
            break;

        case State::GameOver:
            window_.clear(sf::Color(60, 20, 25));
            drawCenteredText("GAME OVER", 200.f, 52, sf::Color(255, 90, 90));
            drawCenteredText("Score: " + std::to_string(score_), 280.f, 26,
                             sf::Color::White);
            drawCenteredText("Press Enter to retry, R to restart the level",
                             340.f, 22, sf::Color::White);
            break;

        case State::Victory:
            window_.clear(sf::Color(20, 60, 35));
            drawCenteredText("YOU WIN!", 180.f, 56, sf::Color(255, 220, 80));
            drawCenteredText("You collected every star in all 3 levels.", 260.f, 24,
                             sf::Color::White);
            drawCenteredText("Final score: " + std::to_string(score_) +
                                 "   Time: " + formatTime(elapsed_),
                             310.f, 26, sf::Color::White);
            drawCenteredText("Press Enter to play again", 380.f, 22,
                             sf::Color::White);
            break;
    }

    window_.display();
}
