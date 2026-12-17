#pragma once
#include "raylib.h"
#include "Grid.h"
#include "Pathfinder.h"

class Snake
{
public:
    void Main();

private:
    static const int screenWidth = 800;
    static const int screenHeight = 800;
    static const int hudHeight = 60;

    int tileSize = 100; // press G in game to resize the grid

    Grid grid;
    std::vector<Tile> body; // [0] = head
    Tile dir, nextDir;
    Tile fruit, fruitTile;
    Route route, shortest;
    int score = 0;
    float stepTimer = 0, aiTime = 0, powerDelay = 0, endTimer = 0;
    bool gameEnded = false, won = false, paused = false;

    void Start();
    void HandleInput();
    void Update(float dt);
    void Step();
    void Plan();
    Tile FreeTile() const;
    bool Hits(Tile c) const;

    void Draw() const;
    Rectangle TileRect(Tile c) const;
};
