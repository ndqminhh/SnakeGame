
#pragma once

#include "raylib.h"
#include <vector>

class Snake
{
public:

    static constexpr int TILE_SIZE = 40;
    static constexpr int HUD_HEIGHT = 100;

    // Default board size.
    int COLUMNS = 25;
    int ROWS = 16;

    // Window dimensions.
    int screenWidth = COLUMNS * TILE_SIZE;
    int screenHeight = ROWS * TILE_SIZE + HUD_HEIGHT;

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

    // Core Snake gameplay
    std::vector<Piece> player;

    Piece fruit;

    // AI power-up fruit
    Piece powerUpFruit;

    bool powerUpActive = false;

    float aiTimer = 0.0f;

    static constexpr float AI_DURATION = 10.0f;

    Vector2 speed;
    Vector2 nextSpeed;

    float moveTimer = 0.0f;
    float moveInterval = 0.15f;

    int score = 0;

    bool gameOver = false;
    bool gameWon = false;

    void HandleInput();
    void ResizeGrid(int columns, int rows);
    void MoveSnake();
    void SpawnFruit();
    void SpawnPowerUp();
    void ActivateAI();
    void DrawPowerUp();
    void DrawGrid();

    bool SamePosition(Vector2 a, Vector2 b);

    // Automatic movement
    bool autoMove = false;

    std::vector<Vector2> autoPath;

    void BuildAutoPath();
    void DrawAutoPath();

    bool IsCellBlocked(int row, int col);
    bool FindSafeMove();

    int autoPathCost = 0;

    // Weighted grid and hotzones
    std::vector<std::vector<int>> cellCosts;

    void InitializeWeightedGrid();
    void GenerateHotzone(int centerRow, int centerCol);
    int GetCellCost(int row, int col) const;
    Color GetCostColor(int cost) const;
    void DrawCostLegend();

    void StartWeightedDemo();
    void DrawSnake();
};
