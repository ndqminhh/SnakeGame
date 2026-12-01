#pragma once

#include "raylib.h"
#include <vector>

class Snake
{
public:

    static constexpr int TILE_SIZE = 40;
    static constexpr int screenWidth = 1000;
    static constexpr int screenHeight = 720;
    static constexpr int HUD_HEIGHT = 80;

    static constexpr int COLUMNS = screenWidth / TILE_SIZE;
    static constexpr int ROWS = (screenHeight - HUD_HEIGHT) / TILE_SIZE;

    struct Piece
    {
        Vector2 position;
        Color color;

        void Draw() const;
    };

    void Main();
    void Start();
    void Update();
    void Draw();

private:

    std::vector<Piece> player;

    Piece fruit;

    Vector2 speed;
    Vector2 nextSpeed;

    float moveTimer = 0.0f;
    float moveInterval = 0.15f;

    int score = 0;

    bool gameOver = false;
    bool gameWon = false;

    void HandleInput();
    void MoveSnake();
    void SpawnFruit();
    void DrawGrid();

    bool SamePosition(Vector2 a, Vector2 b);

    // Automatic movement
    bool autoMove = false;

    std::vector<Vector2> autoPath;

    void BuildAutoPath();
    bool TryAutoPath(const std::vector<Vector2>& waypoints);
    void DrawAutoPath();
};