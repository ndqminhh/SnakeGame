# Snake Game

A classic grid-based Snake game developed in C++ using [raylib](https://www.raylib.com/). Play manually or let the snake follow a calculated path to the next fruit using automatic movement.

## Game Preview

![Snake Game gameplay preview](preview.png)

## Features

- Grid-based movement with arrow keys or WASD
- Random fruit spawning and snake growth
- Score tracking and gradually increasing movement speed
- Wall and self-collision detection
- Game-over screen and restart functionality
- Automatic movement mode with a visible route to the fruit
- Coordinate-based route calculation without traditional AI pathfinding algorithms

## Controls

| Key | Action |
| --- | --- |
| Arrow keys / WASD | Move the snake |
| F | Toggle automatic movement |
| R | Restart the game |
| Esc | Exit the game |

## Automatic Movement

Press **F** to enable automatic movement. The snake calculates a route from its head to the current fruit using horizontal and vertical grid coordinates. The route is drawn on the board and updated when the fruit is collected.

This approach uses coordinate calculations and collision checks instead of traditional AI pathfinding algorithms such as A* or BFS. If no supported safe route is available, the player can switch back to manual movement.

## Requirements

- C++ compiler with C++11 or later support
- raylib
- Visual Studio with the Desktop development with C++ workload, or another C++ development environment configured for raylib

## Build and Run

1. Clone or download this repository.
2. Open the Visual Studio solution/project if provided, or add the source files to a C++ project configured for raylib.
3. Make sure raylib is installed and linked correctly.
4. Build the project and run it.
5. Use the controls above to play.

## Source Files

| File | Purpose |
| --- | --- |
| `main.cpp` | Program entry point |
| `Snake.h` | Snake class, game state and function declarations |
| `Snake.cpp` | Game loop, movement, collision checks, fruit spawning, rendering and automatic movement |

## Technologies

- C++
- raylib
- Visual Studio
