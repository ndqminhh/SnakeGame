#include "Snake.h"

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

    autoMove = false;
    autoPath.clear();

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

    SpawnFruit();
}

void Snake::Update()
{
    if (IsKeyPressed(KEY_R))
    {
        Start();
        return;
    }

    if (gameOver || gameWon)
    {
        return;
    }

    if (IsKeyPressed(KEY_F))
    {
        autoMove = !autoMove;

        autoPath.clear();

        nextSpeed = speed;

        if (autoMove)
        {
            BuildAutoPath();
        }
    }

    if (!autoMove)
    {
        HandleInput();
    }

    if (autoMove && autoPath.empty())
    {
        moveTimer = 0.0f;
        return;
    }

    moveTimer += GetFrameTime();

    if (moveTimer >= moveInterval)
    {
        moveTimer -= moveInterval;

        if (autoMove)
        {
            Vector2 head = player[0].position;

            Vector2 nextPosition = autoPath[0];

            nextSpeed = {
                nextPosition.x - head.x,
                nextPosition.y - head.y
            };

            autoPath.erase(autoPath.begin());
        }

        MoveSnake();

        if (autoMove && autoPath.empty() && !gameOver && !gameWon)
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

    if (newPosition.x < 0 || newPosition.x >= COLUMNS * TILE_SIZE || newPosition.y < 0 || newPosition.y >= ROWS * TILE_SIZE)
    {
        gameOver = true;
        return;
    }

    bool eatingFruit = SamePosition(newPosition, fruit.position);

    int bodyCount = (int)player.size();

    if (!eatingFruit)
    {
        bodyCount--;
    }

    for (int i = 0; i < bodyCount; i++)
    {
        if (SamePosition(newPosition, player[i].position))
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

    if (eatingFruit)
    {
        score++;

        if (moveInterval > 0.07f)
        {
            moveInterval -= 0.005f;
        }

        SpawnFruit();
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

            if (!occupied)
            {
                emptyTiles.push_back(position);
            }
        }
    }

    if (emptyTiles.empty())
    {
        gameWon = true;
        return;
    }

    int index = GetRandomValue(0, (int)emptyTiles.size() - 1);

    fruit.position = emptyTiles[index];
}

void Snake::DrawGrid()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLUMNS; col++)
        {
            Color tileColor;

            if ((row + col) % 2 == 0)
            {
                tileColor = Color{ 205, 230, 185, 255 };
            }
            else
            {
                tileColor = Color{ 185, 215, 165, 255 };
            }

            DrawRectangle(
                col * TILE_SIZE,
                row * TILE_SIZE + HUD_HEIGHT,
                TILE_SIZE,
                TILE_SIZE,
                tileColor
            );
        }
    }
}

void Snake::Draw()
{
    DrawGrid();

    DrawAutoPath();

    for (const Piece& piece : player)
    {
        piece.Draw();
    }

    if (!gameWon)
    {
        DrawCircle(
            (int)fruit.position.x + TILE_SIZE / 2,
            (int)fruit.position.y + HUD_HEIGHT + TILE_SIZE / 2,
            TILE_SIZE / 2 - 5,
            RED
        );
    }

    DrawRectangle(0, 0, screenWidth, HUD_HEIGHT, DARKGREEN);

    DrawText("SNAKE GAME", 20, 15, 30, WHITE);

    DrawText(
        TextFormat("Score: %i", score),
        screenWidth - 180,
        25,
        25,
        WHITE
    );

    DrawText(
        "Arrow Keys / WASD to move | R to restart | F to Auto Mode",
        20,
        50,
        16,
        WHITE
    );

    if (autoMove)
    {
        DrawText(
            autoPath.empty() && !gameWon
            ? "AUTO: NO CLEAR PATH"
            : "AUTO: ON",
            600,
            50,
            16,
            YELLOW
        );
    }
    else
    {
        DrawText(
            "AUTO: OFF",
            600,
            50,
            16,
            WHITE
        );
    }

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

void Snake::BuildAutoPath()
{
    autoPath.clear();

    Vector2 head = player[0].position;
    Vector2 target = fruit.position;

    if (TryAutoPath({{ target.x, head.y }, target}))
    {
        return;
    }

    if (TryAutoPath({{ head.x, target.y }, target}))
    {
        return;
    }

    for (int row = 0; row < ROWS; row++)
    {
        float y = (float)(row * TILE_SIZE);

        if (TryAutoPath({{ head.x, y }, { target.x, y }, target}))
        {
            return;
        }
    }

    for (int col = 0; col < COLUMNS; col++)
    {
        float x = (float)(col * TILE_SIZE);

        if (TryAutoPath({{ x, head.y }, { x, target.y }, target}))
        {
            return;
        }
    }
}

bool Snake::TryAutoPath(const std::vector<Vector2>& waypoints)
{
    std::vector<Vector2> candidatePath;

    std::vector<Vector2> simulatedSnake;

    for (const Piece& piece : player)
    {
        simulatedSnake.push_back(piece.position);
    }

    Vector2 direction = speed;

    for (Vector2 waypoint : waypoints)
    {
        while (!SamePosition(simulatedSnake[0], waypoint))
        {
            Vector2 current = simulatedSnake[0];

            Vector2 step = { 0, 0 };

            if (current.x < waypoint.x)
            {
                step.x = TILE_SIZE;
            }
            else if (current.x > waypoint.x)
            {
                step.x = -TILE_SIZE;
            }

            else if (current.y < waypoint.y)
            {
                step.y = TILE_SIZE;
            }
            else if (current.y > waypoint.y)
            {
                step.y = -TILE_SIZE;
            }

            if (step.x == -direction.x &&
                step.y == -direction.y)
            {
                return false;
            }

            Vector2 nextPosition = {
                current.x + step.x,
                current.y + step.y
            };

            if (nextPosition.x < 0 ||
                nextPosition.x >= COLUMNS * TILE_SIZE ||
                nextPosition.y < 0 ||
                nextPosition.y >= ROWS * TILE_SIZE)
            {
                return false;
            }

            bool eatingFruit = SamePosition(nextPosition, fruit.position);

            int bodyCount = (int)simulatedSnake.size();

            if (!eatingFruit)
            {
                bodyCount--;
            }

            for (int i = 0; i < bodyCount; i++)
            {
                if (SamePosition(nextPosition, simulatedSnake[i]))
                {
                    return false;
                }
            }

            candidatePath.push_back(nextPosition);

            simulatedSnake.insert(simulatedSnake.begin(), nextPosition);

            if (eatingFruit)
            {
                autoPath = candidatePath;
                return true;
            }

            simulatedSnake.pop_back();

            direction = step;
        }
    }

    return false;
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