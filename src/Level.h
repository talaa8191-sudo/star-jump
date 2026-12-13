#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Level data for Star Jump (Qafzat al-Nujoom / قفزة النجوم)
// A level is a set of platforms, collectible stars, patrolling spiky
// enemies, a portal and a player spawn point. All coordinates are in
// window space (960 x 600). Pits are simply gaps between platforms:
// falling below the window costs one heart.
// ---------------------------------------------------------------------------

struct Platform {
    float x, y, w, h;
    bool moving = false;       // only used in level 3
    float moveRange = 0.f;     // horizontal travel distance (px)
    float moveSpeed = 0.f;     // px per second
    float baseX = 0.f;         // start x, used to animate the platform
};

struct Star {
    float x, y;
    bool collected = false;
};

struct Enemy {
    float x, y;                // top-left of the spike block
    float minX, maxX;          // patrol range
    float speed;               // px per second
    int direction = 1;
};

struct Level {
    std::string name;
    sf::Vector2f spawn;        // player spawn point
    sf::Vector2f portal;       // portal position (top-left, 56x72)
    std::vector<Platform> platforms;
    std::vector<Star> stars;
    std::vector<Enemy> enemies;
};

// Builds one of the three levels (index 0..2). Throws std::out_of_range
// for any other index.
Level buildLevel(int index);

// Number of levels in the game.
constexpr int kLevelCount = 3;

// Stars per level (the portal opens only after collecting all of them).
constexpr int kStarsPerLevel = 5;

// Points awarded per star.
constexpr int kPointsPerStar = 100;
