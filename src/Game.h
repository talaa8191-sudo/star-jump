#pragma once

#include <SFML/Graphics.hpp>

#include "Level.h"

// ---------------------------------------------------------------------------
// Star Jump (Qafzat al-Nujoom / قفزة النجوم)
// A small 2D platformer in C++17 with SFML.
//
// Controls:
//   Move ......... Left / Right arrows or A / D
//   Jump ......... Space / W / Up  (press again mid-air for a double jump)
//   Pause ....... P or Escape
//   Start/Retry . Enter
//
// Rules:
//   * Collect all 5 stars in a level (100 points each) to open the portal.
//   * Touch the open portal to finish the level.
//   * Spiky enemies and pits cost one heart. You have 3 hearts.
//   * Lose all hearts and the game is over.
// ---------------------------------------------------------------------------

class Game {
public:
    Game();

    // Runs the main loop until the window is closed.
    void run();

private:
    enum class State { Menu, Playing, Paused, LevelComplete, GameOver, Victory };

    static constexpr unsigned int kWindowWidth = 960;
    static constexpr unsigned int kWindowHeight = 600;
    static constexpr float kGravity = 1800.f;
    static constexpr float kMoveSpeed = 320.f;
    static constexpr float kJumpVelocity = -720.f;

    void processEvents();
    void update(float dt);
    void render();

    void loadLevel(int index);
    void resetPlayer();
    void loseHeart();
    void drawCenteredText(const std::string& text, float y, unsigned int size,
                          sf::Color color);
    void drawHud();
    void drawWorld();
    void drawPlayer();
    void drawPortal();
    bool rectsOverlap(const sf::FloatRect& a, const sf::FloatRect& b) const;
    std::string formatTime(float seconds) const;

    sf::RenderWindow window_;
    sf::Font font_;
    bool hasFont_ = false;

    State state_ = State::Menu;
    Level level_;
    int levelIndex_ = 0;
    int score_ = 0;
    int starsCollected_ = 0;
    int hearts_ = 3;
    float elapsed_ = 0.f;

    // Player state.
    sf::Vector2f playerPos_{60.f, 470.f};
    sf::Vector2f playerVel_{0.f, 0.f};
    bool onGround_ = false;
    int jumpsUsed_ = 0;
    float invulnerableTimer_ = 0.f;  // seconds of protection after a hit
    float blinkTimer_ = 0.f;

    bool jumpPressed_ = false;  // edge detection for the jump key
};
