#include "Snake.h"
#include <algorithm>
#include <cmath>
#include <queue>
#include <limits>
#include <functional>
#include <utility>

void Snake::Piece::Draw() const
{
    DrawRectangle(
        (int)position.x + 2,
        (int)position.y + HUD_HEIGHT + 2,
        TILE_SIZE - 4,
        TILE_SIZE - 4,
        color
    );
}

void Snake::Main()
{
    InitWindow(screenWidth, screenHeight, "Snake Game");

    SetTargetFPS(60);

    Start();

    while (!WindowShouldClose())
    {
        Update();

        BeginDrawing();

        ClearBackground(RAYWHITE);

        Draw();

        EndDrawing();
    }

    CloseWindow();
}

void Snake::Start()
{
    player.clear();

    InitializeWeightedGrid();

    autoMove = false;
    autoPath.clear();
    autoPathCost = 0;

    aiTimer = 0.0f;
    powerUpActive = false;

    score = 0;

    gameOver = false;
    gameWon = false;

    moveTimer = 0.0f;
    moveInterval = 0.15f;

    speed = { TILE_SIZE, 0 };
    nextSpeed = speed;

    float startX = (COLUMNS / 2) * TILE_SIZE;
    float startY = (ROWS / 2) * TILE_SIZE;

    Piece head;

    head.position = { startX, startY };
    head.color = DARKGREEN;

    player.push_back(head);

    for (int i = 1; i <= 2; i++)
    {
        Piece body;

        body.position = {startX - i * TILE_SIZE, startY};

        body.color = GREEN;

        player.push_back(body);
    }

    fruit.color = RED;
    powerUpFruit.color = PURPLE;

    SpawnFruit();
    SpawnPowerUp();
}



void Snake::Update()
{
    // Weighted pathfinding demonstration.
    if (IsKeyPressed(KEY_F1))
    {
        StartWeightedDemo();
        return;
    }

    // Change grid size.
    if (IsKeyPressed(KEY_ONE))
    {
        ResizeGrid(20, 12);
        return;
    }

    if (IsKeyPressed(KEY_TWO))
    {
        ResizeGrid(25, 16);
        return;
    }

    if (IsKeyPressed(KEY_THREE))
    {
        ResizeGrid(30, 18);
        return;
    }

    if (IsKeyPressed(KEY_R))
    {
        Start();
        return;
    }

    if (gameOver || gameWon)
    {
        return;
    }

    float deltaTime = GetFrameTime();

    // Update AI countdown using elapsed time.
    if (autoMove)
    {
        aiTimer -= deltaTime;

        if (aiTimer <= 0.0f)
        {
            aiTimer = 0.0f;

            autoMove = false;

            autoPath.clear();
            autoPathCost = 0;

            nextSpeed = speed;
        }
    }

    // Player input is ignored during AI mode.
    if (!autoMove)
    {
        HandleInput();
    }

    moveTimer += deltaTime;

    if (moveTimer >= moveInterval)
    {
        moveTimer -= moveInterval;

        if (autoMove)
        {
            // Recalculate before every movement.
            BuildAutoPath();

            if (!autoPath.empty())
            {
                Vector2 head = player[0].position;

                Vector2 nextPosition = autoPath[0];

                nextSpeed = {
                    nextPosition.x - head.x,
                    nextPosition.y - head.y
                };
            }
            else
            {
                if (!FindSafeMove())
                {
                    gameOver = true;
                    return;
                }
            }
        }

        MoveSnake();

        // Refresh the displayed route.
        if (autoMove && !gameOver && !gameWon)
        {
            BuildAutoPath();
        }
    }
}

void Snake::HandleInput()
{
    if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && speed.y == 0)
    {
        nextSpeed = { 0, -TILE_SIZE };
    }

    else if ((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && speed.y == 0)
    {
        nextSpeed = { 0, TILE_SIZE };
    }

    else if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && speed.x == 0)
    {
        nextSpeed = { -TILE_SIZE, 0 };
    }

    else if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && speed.x == 0)
    {
        nextSpeed = { TILE_SIZE, 0 };
    }
}

bool Snake::SamePosition(Vector2 a, Vector2 b)
{
    return a.x == b.x && a.y == b.y;
}


void Snake::MoveSnake()
{
    speed = nextSpeed;

    Vector2 newPosition = {
        player[0].position.x + speed.x,
        player[0].position.y + speed.y
    };

    // Boundary collision.
    if (newPosition.x < 0 ||
        newPosition.x >= COLUMNS * TILE_SIZE ||
        newPosition.y < 0 ||
        newPosition.y >= ROWS * TILE_SIZE)
    {
        gameOver = true;
        return;
    }

    bool eatingFruit =
        SamePosition(newPosition, fruit.position);

    bool eatingPowerUp =
        powerUpActive &&
        SamePosition(newPosition, powerUpFruit.position);

    bool growing = eatingFruit || eatingPowerUp;

    int bodyCount = (int)player.size();

    if (!growing)
    {
        bodyCount--;
    }

    // Body collision.
    for (int i = 0; i < bodyCount; i++)
    {
        if (SamePosition(
            newPosition,
            player[i].position))
        {
            gameOver = true;
            return;
        }
    }

    player[0].color = GREEN;

    Piece newHead;

    newHead.position = newPosition;
    newHead.color = DARKGREEN;

    player.insert(player.begin(), newHead);

    if (growing)
    {
        score++;

        if (moveInterval > 0.07f)
        {
            moveInterval = std::max(
                0.07f,
                moveInterval - 0.005f
            );
        }

        if (eatingPowerUp)
        {
            powerUpActive = false;

            ActivateAI();

            SpawnPowerUp();
        }

        if (eatingFruit)
        {
            SpawnFruit();
        }
    }
    else
    {
        player.pop_back();
    }
}

void Snake::SpawnFruit()
{
    std::vector<Vector2> emptyTiles;

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLUMNS; col++)
        {
            Vector2 position = {
                (float)(col * TILE_SIZE),
                (float)(row * TILE_SIZE)
            };

            bool occupied = false;

            for (const Piece& piece : player)
            {
                if (SamePosition(position, piece.position))
                {
                    occupied = true;
                    break;
                }
            }

            // Avoid overlapping the power-up.
            if (powerUpActive &&
                SamePosition(position, powerUpFruit.position))
            {
                occupied = true;
            }

            if (!occupied)
            {
                emptyTiles.push_back(position);
            }
        }
    }

    if (emptyTiles.empty())
    {
        // The only free cell may contain the power-up.
        if (powerUpActive)
        {
            fruit.position = powerUpFruit.position;
            powerUpActive = false;
            return;
        }

        gameWon = true;
        return;
    }

    int index = GetRandomValue(
        0,
        (int)emptyTiles.size() - 1
    );

    fruit.position = emptyTiles[index];
}



void Snake::DrawGrid()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLUMNS; col++)
        {
            int cost = GetCellCost(row, col);

            Color tileColor = GetCostColor(cost);

            // Preserve checkerboard appearance for normal cells.
            if (cost == 1)
            {
                if ((row + col) % 2 == 0)
                {
                    tileColor = Color{ 205, 230, 185, 255 };
                }
                else
                {
                    tileColor = Color{ 185, 215, 165, 255 };
                }
            }

            int x = col * TILE_SIZE;
            int y = row * TILE_SIZE + HUD_HEIGHT;

            DrawRectangle(
                x,
                y,
                TILE_SIZE,
                TILE_SIZE,
                tileColor
            );

            // Draw subtle grid outlines.
            DrawRectangleLines(
                x,
                y,
                TILE_SIZE,
                TILE_SIZE,
                Fade(BLACK, 0.08f)
            );

            // Display traversal costs inside hotzone cells.
            if (cost > 1)
            {
                DrawText(
                    TextFormat("%i", cost),
                    x + 5,
                    y + 4,
                    14,
                    Fade(BLACK, 0.65f)
                );
            }
        }
    }
}


void Snake::Draw()
{
    DrawGrid();

    DrawAutoPath();

    DrawPowerUp();

    DrawSnake();

    if (!gameWon)
    {
        DrawCircle(
            (int)fruit.position.x + TILE_SIZE / 2,
            (int)fruit.position.y + HUD_HEIGHT + TILE_SIZE / 2,
            TILE_SIZE / 2 - 5,
            RED
        );
    }


    // ========================================
    // HUD
    // ========================================

    DrawRectangle(
        0, 0,
        screenWidth,
        HUD_HEIGHT,
        DARKGREEN
    );

    // Game title.
    DrawText("AI SNAKE", 20, 10, 28, WHITE);

    // Movement controls.
    DrawText(
        "WASD / Arrows: Move | R: Restart",
        20,
        44,
        16,
        WHITE
    );

    // Grid size controls.
    DrawText(
        "1: Small | 2: Medium | 3: Large | F1: Demo",
        20,
        70,
        16,
        WHITE
    );

    // Score.
    DrawText(
        TextFormat("Score: %i", score),
        screenWidth - 150,
        10,
        24,
        WHITE
    );

    // Current grid size.
    DrawText(
        TextFormat("Grid: %i x %i", COLUMNS, ROWS),
        screenWidth - 150,
        40,
        16,
        WHITE
    );

    // AI status.
    int modeX = screenWidth / 2 - 90;

    if (autoMove)
    {
        DrawText(
            TextFormat("AI MODE: %.1fs", aiTimer),
            modeX,
            10,
            20,
            YELLOW
        );

        DrawRectangle(
            modeX, 36, 180, 8,
            Fade(BLACK, 0.4f)
        );

        DrawRectangle(
            modeX,
            36,
            (int)(180 * aiTimer / AI_DURATION),
            8,
            YELLOW
        );

        if (autoPath.empty())
        {
            DrawText(
                "NO PATH - SAFE MOVE",
                modeX,
                50,
                16,
                ORANGE
            );
        }
        else
        {
            DrawText(
                TextFormat(
                    "Steps: %i | Cost: %i",
                    (int)autoPath.size(),
                    autoPathCost
                ),
                modeX,
                50,
                16,
                WHITE
            );
        }
    }
    else
    {
        DrawText(
            "MODE: HUMAN",
            modeX,
            15,
            20,
            WHITE
        );
    }

    DrawCostLegend();

    if (gameOver || gameWon)
    {
        DrawRectangle(
            0,
            0,
            screenWidth,
            screenHeight,
            Fade(BLACK, 0.75f)
        );

        const char* title = gameWon ? "YOU WIN!" : "GAME OVER";

        int titleWidth = MeasureText(title, 60);

        DrawText(
            title,
            screenWidth / 2 - titleWidth / 2,
            screenHeight / 2 - 100,
            60,
            gameWon ? GOLD : RED
        );

        const char* scoreText = TextFormat("Final Score: %i", score);

        DrawText(
            scoreText,
            screenWidth / 2 - MeasureText(scoreText, 30) / 2,
            screenHeight / 2,
            30,
            WHITE
        );

        const char* restartText = "Press R to Restart";

        DrawText(
            restartText,
            screenWidth / 2 - MeasureText(restartText, 25) / 2,
            screenHeight / 2 + 60,
            25,
            WHITE
        );
    }
}

void Snake::DrawAutoPath()
{
    if (!autoMove || autoPath.empty())
    {
        return;
    }

    Vector2 previous = player[0].position;

    previous.x += TILE_SIZE / 2;
    previous.y += HUD_HEIGHT + TILE_SIZE / 2;

    for (Vector2 position : autoPath)
    {
        Vector2 center = {
            position.x + TILE_SIZE / 2,
            position.y + HUD_HEIGHT + TILE_SIZE / 2
        };

        DrawLineEx(
            previous,
            center,
            4.0f,
            SKYBLUE
        );

        DrawCircleV(center, 5.0f, BLUE);

        previous = center;
    }
}

// ========================================
// WEIGHTED GRID AND HOTZONES
// ========================================

void Snake::InitializeWeightedGrid()
{
    // Every cell starts with a normal cost of 1.
    cellCosts.assign(
        ROWS,
        std::vector<int>(COLUMNS, 1)
    );

    // Generate two hotzones.
    GenerateHotzone(ROWS / 3, COLUMNS / 3);

    GenerateHotzone(
        ROWS * 2 / 3,
        COLUMNS * 2 / 3
    );
}

void Snake::GenerateHotzone(int centerRow, int centerCol)
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLUMNS; col++)
        {
            // Manhattan distance from the center.
            int distance =
                std::abs(row - centerRow) +
                std::abs(col - centerCol);

            // Center = 5, decreasing toward the edges.
            int cost = std::max(1, 5 - distance);

            // Preserve the highest cost when hotzones overlap.
            cellCosts[row][col] = std::max(
                cellCosts[row][col],
                cost
            );
        }
    }
}

int Snake::GetCellCost(int row, int col) const
{
    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLUMNS)
    {
        return 1;
    }

    return cellCosts[row][col];
}

Color Snake::GetCostColor(int cost) const
{
    switch (cost)
    {
    case 1:
        return Color{ 205, 230, 185, 255 };

    case 2:
        return Color{ 245, 223, 146, 255 };

    case 3:
        return Color{ 242, 182, 109, 255 };

    case 4:
        return Color{ 233, 133, 80, 255 };

    case 5:
        return Color{ 219, 81, 69, 255 };

    default:
        return WHITE;
    }
}


void Snake::DrawCostLegend()
{
    int startX = screenWidth - 235;
    int startY = 70;

    DrawText(
        "Cost:",
        startX,
        startY + 2,
        16,
        WHITE
    );

    for (int cost = 1; cost <= 5; cost++)
    {
        int x = startX + 50 + (cost - 1) * 35;

        DrawRectangle(
            x,
            startY,
            22,
            20,
            GetCostColor(cost)
        );

        DrawText(
            TextFormat("%i", cost),
            x + 6,
            startY + 2,
            16,
            BLACK
        );
    }
}



// ========================================
// DIJKSTRA PATHFINDING
// ========================================

bool Snake::IsCellBlocked(int row, int col)
{
    // Outside the grid.
    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLUMNS)
    {
        return true;
    }

    Vector2 position = {
        (float)(col * TILE_SIZE),
        (float)(row * TILE_SIZE)
    };

    // Treat the entire body, including the tail,
    // as an obstacle. Exclude the head.
    for (int i = 1; i < (int)player.size(); i++)
    {
        if (SamePosition(position, player[i].position))
        {
            return true;
        }
    }

    return false;
}

void Snake::BuildAutoPath()
{
    autoPath.clear();
    autoPathCost = 0;

    if (player.empty() || gameWon || gameOver)
    {
        return;
    }

    int startRow = (int)player[0].position.y / TILE_SIZE;
    int startCol = (int)player[0].position.x / TILE_SIZE;

    int targetRow = (int)fruit.position.y / TILE_SIZE;
    int targetCol = (int)fruit.position.x / TILE_SIZE;

    const int INF = std::numeric_limits<int>::max();

    // Store the cheapest known cost for each cell.
    std::vector<std::vector<int>> distance(
        ROWS,
        std::vector<int>(COLUMNS, INF)
    );

    // Store the previous cell for path reconstruction.
    std::vector<std::vector<int>> parent(
        ROWS,
        std::vector<int>(COLUMNS, -1)
    );

    // Pair: total cost, cell index.
    using QueueNode = std::pair<int, int>;

    std::priority_queue<
        QueueNode,
        std::vector<QueueNode>,
        std::greater<QueueNode>
    > openSet;

    int startIndex = startRow * COLUMNS + startCol;

    distance[startRow][startCol] = 0;

    openSet.push({ 0, startIndex });

    // Four legal movement directions.
    const int dRow[4] = { -1, 1, 0, 0 };
    const int dCol[4] = { 0, 0, -1, 1 };

    while (!openSet.empty())
    {
        int currentCost = openSet.top().first;
        int currentIndex = openSet.top().second;

        openSet.pop();

        int row = currentIndex / COLUMNS;
        int col = currentIndex % COLUMNS;

        // Ignore outdated queue entries.
        if (currentCost != distance[row][col])
        {
            continue;
        }

        // Target reached.
        if (row == targetRow && col == targetCol)
        {
            break;
        }

        // Explore all neighboring cells.
        for (int i = 0; i < 4; i++)
        {
            int newRow = row + dRow[i];
            int newCol = col + dCol[i];

            if (IsCellBlocked(newRow, newCol))
            {
                continue;
            }

            // Prevent reversing direction on the first move.
            if (row == startRow && col == startCol)
            {
                float dx = (float)(dCol[i] * TILE_SIZE);
                float dy = (float)(dRow[i] * TILE_SIZE);

                if (dx == -speed.x && dy == -speed.y)
                {
                    continue;
                }
            }

            // Use the cost of entering the next cell.
            int newCost =
                currentCost + GetCellCost(newRow, newCol);

            // A cheaper route has been discovered.
            if (newCost < distance[newRow][newCol])
            {
                distance[newRow][newCol] = newCost;

                parent[newRow][newCol] = currentIndex;

                int newIndex =
                    newRow * COLUMNS + newCol;

                openSet.push({ newCost, newIndex });
            }
        }
    }

    // No valid route exists.
    if (distance[targetRow][targetCol] == INF)
    {
        return;
    }

    autoPathCost = distance[targetRow][targetCol];

    // Reconstruct the route from target to head.
    int current = targetRow * COLUMNS + targetCol;

    while (current != startIndex)
    {
        int row = current / COLUMNS;
        int col = current % COLUMNS;

        autoPath.push_back({
            (float)(col * TILE_SIZE),
            (float)(row * TILE_SIZE)
            });

        current = parent[row][col];
    }

    // Reverse the route into movement order.
    std::reverse(autoPath.begin(), autoPath.end());
}


bool Snake::FindSafeMove()
{
    const int dRow[4] = { -1, 1, 0, 0 };
    const int dCol[4] = { 0, 0, -1, 1 };

    int row = (int)player[0].position.y / TILE_SIZE;
    int col = (int)player[0].position.x / TILE_SIZE;

    int bestCost = 999999;
    bool found = false;

    for (int i = 0; i < 4; i++)
    {
        int newRow = row + dRow[i];
        int newCol = col + dCol[i];

        if (IsCellBlocked(newRow, newCol))
        {
            continue;
        }

        Vector2 direction = {
            (float)(dCol[i] * TILE_SIZE),
            (float)(dRow[i] * TILE_SIZE)
        };

        // Do not reverse direction.
        if (direction.x == -speed.x &&
            direction.y == -speed.y)
        {
            continue;
        }

        int cost = GetCellCost(newRow, newCol);

        if (cost < bestCost)
        {
            bestCost = cost;
            nextSpeed = direction;
            found = true;
        }
    }

    return found;
}


// ========================================
// AI POWER-UP SYSTEM
// ========================================

void Snake::SpawnPowerUp()
{
    powerUpActive = false;

    if (gameOver || gameWon)
    {
        return;
    }

    std::vector<Vector2> emptyTiles;

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLUMNS; col++)
        {
            Vector2 position = {
                (float)(col * TILE_SIZE),
                (float)(row * TILE_SIZE)
            };

            bool occupied = false;

            for (const Piece& piece : player)
            {
                if (SamePosition(position, piece.position))
                {
                    occupied = true;
                    break;
                }
            }

            // Do not overlap regular fruit.
            if (SamePosition(position, fruit.position))
            {
                occupied = true;
            }

            if (!occupied)
            {
                emptyTiles.push_back(position);
            }
        }
    }

    if (emptyTiles.empty())
    {
        return;
    }

    int index = GetRandomValue(
        0,
        (int)emptyTiles.size() - 1
    );

    powerUpFruit.position = emptyTiles[index];

    powerUpFruit.color = PURPLE;

    powerUpActive = true;
}

void Snake::ActivateAI()
{
    autoMove = true;

    // Activate or refresh the 10-second timer.
    aiTimer = AI_DURATION;

    nextSpeed = speed;

    BuildAutoPath();
}

void Snake::DrawPowerUp()
{
    if (!powerUpActive || gameWon)
    {
        return;
    }

    float x = powerUpFruit.position.x
        + TILE_SIZE / 2;

    float y = powerUpFruit.position.y
        + HUD_HEIGHT + TILE_SIZE / 2;

    // Animated glow.
    float pulse = 3.0f
        + std::sin((float)GetTime() * 5.0f) * 2.0f;

    DrawCircle(
        (int)x,
        (int)y,
        TILE_SIZE / 2 - 2 + pulse,
        Fade(PURPLE, 0.25f)
    );

    DrawCircle(
        (int)x,
        (int)y,
        TILE_SIZE / 2 - 5,
        PURPLE
    );

    DrawCircleLines(
        (int)x,
        (int)y,
        TILE_SIZE / 2 - 5,
        VIOLET
    );

    // Lightning symbol.
    DrawText(
        "AI",
        (int)x - MeasureText("AI", 16) / 2,
        (int)y - 8,
        16,
        WHITE
    );
}


// ========================================
// GRID RESIZING
// ========================================

void Snake::ResizeGrid(int columns, int rows)
{
    COLUMNS = columns;
    ROWS = rows;

    screenWidth = COLUMNS * TILE_SIZE;

    screenHeight =
        ROWS * TILE_SIZE + HUD_HEIGHT;

    // Resize the Raylib window.
    SetWindowSize(screenWidth, screenHeight);

    // Reset the game using the new dimensions.
    Start();
}


void Snake::StartWeightedDemo()
{
    Start();

    // Clear all existing hotzones.
    cellCosts.assign(
        ROWS,
        std::vector<int>(COLUMNS, 1)
    );

    int centerRow = ROWS / 2;
    int centerCol = COLUMNS / 2;

    // Create one central hotzone.
    GenerateHotzone(centerRow, centerCol);

    player.clear();

    int headCol = centerCol - 4;

    // Create a three-piece snake.
    for (int i = 0; i < 3; i++)
    {
        Piece piece;

        piece.position = {
            (float)((headCol - i) * TILE_SIZE),
            (float)(centerRow * TILE_SIZE)
        };

        piece.color = i == 0
            ? DARKGREEN
            : GREEN;

        player.push_back(piece);
    }

    // Place fruit across the hotzone.
    fruit.position = {
        (float)((centerCol + 4) * TILE_SIZE),
        (float)(centerRow * TILE_SIZE)
    };

    speed = { TILE_SIZE, 0 };
    nextSpeed = speed;

    powerUpActive = false;

    SpawnPowerUp();

    // Slow down movement for demonstration.
    moveInterval = 0.35f;

    ActivateAI();
}

void Snake::DrawSnake()
{
    for (int i = (int)player.size() - 1;
        i >= 0; i--)
    {
        float x = player[i].position.x;
        float y = player[i].position.y
            + HUD_HEIGHT;

        Rectangle rect = {
            x + 1,
            y + 1,
            (float)TILE_SIZE - 2,
            (float)TILE_SIZE - 2
        };

        Color bodyColor;

        if (i == 0)
        {
            bodyColor = autoMove
                ? Color{ 35, 105, 180, 255 }
            : Color{ 23, 108, 56, 255 };
        }
        else
        {
            bodyColor = autoMove
                ? Color{ 65, 165, 220, 255 }
            : Color{ 65, 175, 90, 255 };
        }

        DrawRectangleRounded(
            rect,
            0.35f,
            8,
            bodyColor
        );

        // Subtle highlight.
        DrawRectangleRounded(
            { x + 7, y + 5, 25, 5 },
            0.5f,
            6,
            Fade(WHITE, 0.2f)
        );

        // Draw eyes on the head.
        if (i == 0)
        {
            Vector2 center = {
                x + TILE_SIZE / 2,
                y + TILE_SIZE / 2
            };

            Vector2 forward = {
                speed.x / TILE_SIZE,
                speed.y / TILE_SIZE
            };

            Vector2 side = {
                -forward.y,
                forward.x
            };

            for (int j = -1; j <= 1; j += 2)
            {
                Vector2 eye = {
                    center.x
                    + forward.x * 8
                    + side.x * 8 * j,

                    center.y
                    + forward.y * 8
                    + side.y * 8 * j
                };

                DrawCircleV(eye, 5, WHITE);

                Vector2 pupil = {
                    eye.x + forward.x * 2,
                    eye.y + forward.y * 2
                };

                DrawCircleV(pupil, 2.5f, BLACK);
            }
        }
    }
}
