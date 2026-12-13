#include "Level.h"

#include <stdexcept>

namespace {

// Small helpers so the level layouts stay readable.
Platform ground(float x, float y, float w, float h) {
    return Platform{x, y, w, h, false, 0.f, 0.f, x};
}

Platform plat(float x, float y, float w, float h = 20.f) {
    return Platform{x, y, w, h, false, 0.f, 0.f, x};
}

Platform movingPlat(float x, float y, float w, float range, float speed) {
    return Platform{x, y, w, 20.f, true, range, speed, x};
}

Enemy enemy(float x, float y, float minX, float maxX, float speed) {
    return Enemy{x, y, minX, maxX, speed, 1};
}

}  // namespace

Level buildLevel(int index) {
    Level level;

    switch (index) {
        case 0: {
            // Level 1: gentle introduction. One slow enemy, wide platforms.
            level.name = "Level 1 - First Steps";
            level.spawn = {60.f, 470.f};
            level.portal = {880.f, 448.f};
            level.platforms = {
                ground(0.f, 540.f, 340.f, 60.f),
                ground(420.f, 540.f, 540.f, 60.f),
                plat(150.f, 430.f, 140.f),
                plat(380.f, 360.f, 140.f),
                plat(600.f, 420.f, 140.f),
                plat(780.f, 330.f, 120.f),
            };
            level.stars = {
                {200.f, 390.f}, {440.f, 320.f}, {660.f, 380.f},
                {830.f, 290.f}, {500.f, 500.f},
            };
            level.enemies = {
                enemy(500.f, 500.f, 440.f, 700.f, 70.f),
            };
            break;
        }
        case 1: {
            // Level 2: two enemies, a wider pit and higher platforms.
            level.name = "Level 2 - Spiky Patrol";
            level.spawn = {60.f, 470.f};
            level.portal = {880.f, 358.f};
            level.platforms = {
                ground(0.f, 540.f, 260.f, 60.f),
                ground(360.f, 540.f, 220.f, 60.f),
                ground(680.f, 540.f, 280.f, 60.f),
                plat(120.f, 430.f, 120.f),
                plat(300.f, 350.f, 120.f),
                plat(480.f, 430.f, 120.f),
                plat(640.f, 340.f, 120.f),
                plat(800.f, 430.f, 120.f),
            };
            level.stars = {
                {170.f, 390.f}, {350.f, 310.f}, {530.f, 390.f},
                {690.f, 300.f}, {850.f, 390.f},
            };
            level.enemies = {
                enemy(400.f, 500.f, 380.f, 540.f, 110.f),
                enemy(760.f, 500.f, 700.f, 900.f, 130.f),
            };
            break;
        }
        case 2: {
            // Level 3: three fast enemies, narrow platforms, a moving
            // platform over the biggest pit, and a high portal.
            level.name = "Level 3 - Star Summit";
            level.spawn = {60.f, 470.f};
            level.portal = {880.f, 268.f};
            level.platforms = {
                ground(0.f, 540.f, 200.f, 60.f),
                ground(300.f, 540.f, 180.f, 60.f),
                ground(760.f, 540.f, 200.f, 60.f),
                plat(100.f, 430.f, 110.f),
                plat(260.f, 340.f, 110.f),
                plat(460.f, 430.f, 100.f),
                plat(620.f, 330.f, 110.f),
                plat(800.f, 340.f, 110.f),
                movingPlat(480.f, 480.f, 110.f, 140.f, 90.f),
            };
            level.stars = {
                {150.f, 390.f}, {310.f, 300.f}, {500.f, 390.f},
                {670.f, 290.f}, {850.f, 300.f},
            };
            level.enemies = {
                enemy(330.f, 500.f, 310.f, 440.f, 150.f),
                enemy(800.f, 500.f, 770.f, 920.f, 170.f),
                enemy(650.f, 290.f, 630.f, 720.f, 120.f),
            };
            break;
        }
        default:
            throw std::out_of_range("buildLevel: invalid level index");
    }

    return level;
}
