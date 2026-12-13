# Star Jump — قفزة النجوم

A small 2D platformer game written in **C++17 with SFML**. This is the C++
version of the web game *Star Jump* (قفزة النجوم).

Collect all **5 stars** in a level (100 points each) to open the portal,
then touch the portal to finish the level. There are **3 levels** with
increasing difficulty, patrolling spiky enemies, pits, a double jump,
a moving platform in level 3, and **3 hearts** — lose them all and the
game is over.

## Controls

| Action | Keys |
| ------ | ---- |
| Move | Left / Right arrows, or A / D |
| Jump (double jump) | Space, W, or Up — press again mid-air |
| Pause | P or Escape |
| Start / retry / next level | Enter |
| Restart current level | R |

## Build and run on Linux (Ubuntu / Debian)

Install the build tools and SFML:

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev
```

Build with CMake:

```bash
cmake -S . -B build
cmake --build build
```

Run the game:

```bash
./build/star-jump
```

The game looks for a system font (DejaVu Sans, Liberation Sans or Ubuntu)
for the HUD and menus. If no font is found, the game still runs — only the
text labels are skipped. On Ubuntu, install one with:

```bash
sudo apt install fonts-dejavu-core
```

## Files

```text
CMakeLists.txt      CMake build (C++17, finds SFML 2.6)
README.md           This file
.gitignore          Ignores build/ and the built binary
src/main.cpp        Entry point
src/Game.h          Game class: states, player, HUD, rendering
src/Game.cpp        Game loop, physics, collisions, drawing
src/Level.h         Level data structures
src/Level.cpp       The 3 level layouts (platforms, stars, enemies)
```

## Requirements

- C++17 compiler (g++ 11+)
- CMake 3.16+
- SFML 2.6 (`graphics`, `window`, `system`)
