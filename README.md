
# AI Snake Game

An AI-powered Snake game developed using C++ and raylib.

The game combines classic Snake gameplay with weighted
pathfinding using Dijkstra's algorithm.

## Gameplay Preview

![AI Snake Gameplay](gameplay.gif)

## Features

- Classic Snake gameplay with keyboard controls.
- Random fruit spawning, snake growth and scoring.
- Boundary and self-collision detection.
- Game-over screen and restart functionality.
- Special AI power-up fruit.
- 10-second automated gameplay mode.
- Dijkstra's weighted pathfinding algorithm.
- Dynamic route recalculation before every AI movement.
- Weighted hotzones with traversal costs from 1 to 5.
- Real-time route visualization and total cost display.
- Three selectable grid sizes.
- Dedicated weighted pathfinding demonstration.
- Different snake colors for human and AI modes.

## Controls

| Key | Action |
| --- | --- |
| WASD / Arrow Keys | Move the snake |
| R | Restart the game |
| 1 | Small grid (20 x 12) |
| 2 | Medium grid (25 x 16) |
| 3 | Large grid (30 x 18) |
| F1 | Weighted pathfinding demonstration |
| ESC | Exit the game |

## Gameplay Mechanics

### Regular Fruit

Red fruit increases the player's score and snake length.
The snake gradually moves faster as more fruit is collected.

### AI Power-Up

Purple fruit activates AI-controlled movement for 10 seconds.

During AI mode:

- The snake changes from green to blue.
- Player movement input is disabled.
- The AI automatically navigates toward regular fruit.
- The route is recalculated before every movement.
- A countdown displays the remaining AI duration.
- Collecting another power-up refreshes the timer.

When the timer expires, control returns to the player
without resetting the snake's position, length or score.

## Weighted Grid and Hotzones

Each grid cell stores an integer traversal cost.

| Cost | Cell Type |
| --- | --- |
| 1 | Normal cell |
| 2 | Low-cost hotzone |
| 3 | Moderate-cost hotzone |
| 4 | High-cost hotzone |
| 5 | Hottest cell |

Hotzones are generated using Manhattan distance.
The center has a cost of 5, and surrounding cells
gradually decrease toward a cost of 1.

All cells remain traversable. Weighted cells do not
affect human movement speed, health or score.

## Pathfinding Algorithm

The game uses Dijkstra's algorithm to calculate the
minimum-cost route from the snake's head to a fruit.

Dijkstra was selected because it guarantees a
minimum-cost route on a grid with positive traversal costs.

The algorithm uses:

- A priority queue to process the lowest-cost cell.
- A distance grid to store the cheapest known costs.
- A parent grid to reconstruct the selected route.
- The snake's body and tail as obstacles.
- Four-directional movement.

The traversal cost is calculated using:

    newCost = currentCost + neighborCellCost

The starting cell is excluded from the total route cost.

Unlike standard Breadth-First Search, Dijkstra considers
the cost of entering each cell rather than only the
number of movement steps.

## Dynamic Replanning

Before every AI movement, the game:

1. Identifies the snake's current head position.
2. Identifies the target fruit.
3. Checks body obstacles and grid boundaries.
4. Calculates the minimum-cost route.
5. Executes only the next movement step.
6. Repeats the process using the updated game state.

If no route exists, the AI attempts a legal,
collision-free movement.

If no legal movement is available, the game ends normally.

## Weighted Pathfinding Demonstration

Press F1 to activate the demonstration mode.

The snake and fruit are placed on opposite sides of
a central hotzone.

This demonstrates how Dijkstra can select a longer
route with a lower total traversal cost instead of
moving directly through expensive cells.

The HUD displays the remaining route steps and cost.

## Grid Sizes

The game supports three selectable grid sizes:

- Small: 20 x 12
- Medium: 25 x 16
- Large: 30 x 18

Changing the grid size restarts the game and regenerates
the weighted environment.

## Requirements

- Windows
- Visual Studio with Desktop Development with C++
- C++ compiler
- raylib
- Git (optional)

## Build and Run

1. Clone the repository:

   git clone https://github.com/ndqminhh/SnakeGame.git

2. Open SnakeGame.slnx in Visual Studio.

3. Ensure the raylib headers and libraries are
   installed and correctly configured.

4. Select the x64 build platform.

5. Build the solution using Ctrl + Shift + B.

6. Run the game using Ctrl + F5.

raylib is available at:
https://www.raylib.com/

## Source Files

| File | Description |
| --- | --- |
| main.cpp | Application entry point |
| Snake.h | Class declarations and game state |
| Snake.cpp | Gameplay, rendering and AI pathfinding |

## Technologies

- C++
- raylib
- Visual Studio
- Git and GitHub
- Dijkstra's Algorithm

## Credits

- Base Snake game and pathfinding concepts developed
  during VGP230 classes.
- raylib by Ramon Santamaria and contributors.
- Graphics rendered using raylib drawing functions.
- ChatGPT assisted with implementation, debugging
  and documentation.