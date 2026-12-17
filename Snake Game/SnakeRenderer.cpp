#include "Snake.h"

// Color of heatmap
static const Color HEATMAPCOLORS[5] = 
{
    {170, 220, 160, 255},
    {250, 235, 140, 255}, 
    {250, 195, 90, 255},
    {240, 140, 60, 255},  
    {200, 80, 60, 255}
};

// return the tiles rectangle
Rectangle Snake::TileRect(Tile c) const
{
    float ox = (screenWidth - grid.cols * tileSize) / 2.0f;
    float oy = hudHeight + (screenHeight - grid.rows * tileSize) / 2.0f;
    return { ox + c.x * tileSize, oy + c.y * tileSize, (float)tileSize, (float)tileSize };
}

// get center of the grid cell
static Vector2 Center(Rectangle r) { return { r.x + r.width / 2, r.y + r.height / 2 }; }

void Snake::Draw() const
{
    ClearBackground(RAYWHITE);
    bool showRoute = aiTime > 0 || IsKeyDown(KEY_LEFT_SHIFT);

    for (int y = 0; y < grid.rows; y++)
        for (int x = 0; x < grid.cols; x++)
        {
            Rectangle r = TileRect({ x, y });
            int cost = grid.Cost({ x, y });
            DrawRectangleRec(r, HEATMAPCOLORS[cost - 1]); // What color the tile should be
            DrawRectangleLinesEx(r, 1, GRAY); // Border Color
            DrawText(TextFormat("%d", cost), (int)r.x + 3, (int)r.y + 3, std::max(10, tileSize / 6), DARKGRAY); // Weight
        }

    // if showRoute is true, show the closest route towards a fruit/buff
    if (showRoute)
    {
        for (Tile c : shortest.tiles) // shortest/fewest moves
        {
            DrawCircleLines((int)Center(TileRect(c)).x, (int)Center(TileRect(c)).y, tileSize * 0.25f, BLACK);
        }
        for (Tile c : route.tiles)    // cheapest/lowest cost
        {
            DrawCircleV(Center(TileRect(c)), tileSize * 0.15f, RED);
        }
    }

    if (fruit.x >= 0)
    {
        // fruit
        Rectangle r = TileRect(fruit);
        float a = tileSize * 0.12f; // maroon part
        float b = tileSize * 0.4f; // green part

        DrawRectangleRec({ r.x + a, r.y + a, r.width - 2 * a, r.height - 2 * a }, MAROON);
        DrawRectangleRec({ r.x + b, r.y + b, r.width - 2 * b, r.height - 2 * b }, GREEN);
    }
    if (fruitTile.x >= 0)
    {
        // power up
        Rectangle p = TileRect(fruitTile);
        Vector2 m = Center(p);
        float outer = tileSize * 0.10f;
        float inner = tileSize * 0.18f; // bigger number = smaller square

        DrawRectangleRec({ p.x + outer, p.y + outer, p.width - 2 * outer, p.height - 2 * outer }, SKYBLUE);
        DrawRectangleRec({ p.x + inner, p.y + inner, p.width - 2 * inner, p.height - 2 * inner }, BLUE);

        int size = std::max(10, tileSize / 3);
        DrawText("AI", (int)m.x - MeasureText("AI", size) / 2, (int)m.y - size / 2, size, WHITE);
    }

    for (size_t i = 0; i < body.size(); i++)
    {
        Rectangle r = TileRect(body[i]);
        float pad = tileSize * 0.1f;
        Color color = won ? (i == 0 ? WHITE : LIME) : (i == 0 ? (aiTime > 0 ? BLUE : DARKBLUE) : BLUE); // color of head
        DrawRectangleRec({ r.x + pad, r.y + pad, r.width - 2 * pad, r.height - 2 * pad }, color);
    }

    // HUD
    const char* mode = aiTime > 0 ? TextFormat("AI  %.1fs", aiTime) : "HUMAN";
    DrawText(TextFormat("Score: %d   Mode: %s", score, mode), 10, 8, 20, aiTime > 0 ? PURPLE : BLACK);
    DrawText("Cost", 590, 8, 20, BLACK);
    for (int i = 0; i < 5; i++)
    {
        DrawRectangle(645 + i * 30, 6, 26, 24, HEATMAPCOLORS[i]);
        DrawText(TextFormat("%d", i + 1), 653 + i * 30, 9, 20, BLACK);
    }

    const char* info = "Arrows: move  Shift: route  G: grid  Space: pause  1/2: tests  P: power-up";
    if (showRoute)
    {
        if (route.Found())
        {
            // if valid route is avaiable print this part
            info = TextFormat("Cheapest: cost %d, %d moves  |  Fewest moves: cost %d, %d moves", route.cost, (int)route.tiles.size(), shortest.cost, (int)shortest.tiles.size());
        }
        else
        {
            // if no valid routes
            info = "NO PATH to fruit - making a safe move";
        }
        DrawText(info, 10, 38, 18, DARKGRAY);
    }

    if (paused || gameEnded)
    {
        // check if the game is won, game over or paused
        const char* text = won ? "YOU WIN!" : gameEnded ? "GAME OVER" : "PAUSED";
        // width of text at font size 50
        int w = MeasureText(text, 50);
        DrawRectangle(screenWidth / 2 - w / 2 - 15, hudHeight + 10, w + 30, 70, Fade(BLACK, 0.7f));
        DrawText(text, screenWidth / 2 - w / 2, hudHeight + 20, 50, WHITE);
    }
}
