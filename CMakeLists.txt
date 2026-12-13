cmake_minimum_required(VERSION 3.16)
project(star-jump-cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# SFML 2.6 (graphics, window, system). Install it first, e.g. on Ubuntu:
#   sudo apt install libsfml-dev
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(star-jump
    src/main.cpp
    src/Game.cpp
    src/Level.cpp
)

target_include_directories(star-jump PRIVATE src)
target_link_libraries(star-jump PRIVATE sfml-graphics sfml-window sfml-system)

# Keep warnings on: they catch real bugs in a platformer (unused
# variables, sign mismatches, shadowed members).
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(star-jump PRIVATE -Wall -Wextra)
endif()
