#include "Snake.h"

static const float STEP_TIME = 1.0f / 3.0f;
static const float AI_DURATION = 10.0f;
static const float POWER_RESPAWN = 8.0f;

void Snake::Main()
{
    InitWindow(screenWidth, screenHeight + hudHeight, "Snake Game");
    SetTargetFPS(60);
    Start(); // after InitWindow so the random seed is set

    while (!WindowShouldClose())
    {
        HandleInput();
        Update(GetFrameTime());
        BeginDrawing();
        Draw();
        EndDrawing();
    }
    CloseWindow();
}

void Snake::Start()
{
    grid.Reset(screenWidth / tileSize, screenHeight / tileSize);
    int zones = std::max(1, grid.cols * grid.rows / 60); // creates a zone for every 60 tiles created
    for (int i = 0; i < zones; i++)
    {
        grid.AddHotzone({ GetRandomValue(0, grid.cols - 1), GetRandomValue(0, grid.rows - 1) });
    }
    body = { { 1, grid.rows / 2 } };
    dir = nextDir = { 1, 0 };
    fruit = {};
    fruitTile = {};
    fruit = FreeTile();
    fruitTile = FreeTile();
    score = 0;
    stepTimer = aiTime = powerDelay = 0;
    endTimer = 2.0f;
    gameEnded = won = paused = false;
    Plan();
}

Tile Snake::FreeTile() const
{
    std::vector<Tile> open;
    for (int y = 0; y < grid.rows; y++)
        for (int x = 0; x < grid.cols; x++)
        {
            Tile c{ x, y };
            if (c != fruit && c != fruitTile && std::find(body.begin(), body.end(), c) == body.end())
                open.push_back(c);
        }
    if (open.empty()) return {};
    return open[GetRandomValue(0, (int)open.size() - 1)];
}

// Wall or body. The tail is excluded because it moves out of the way.
bool Snake::Hits(Tile c) const
{
    return !grid.Inside(c) || std::find(body.begin(), body.end() - 1, c) != body.end() - 1;
}

// Cheapest route from the head to whichever fruit costs less to reach
// ai checking eveyr step to see if there is a closer path towards the target
// uses the Dijkstraa's algorithm
void Snake::Plan()
{
    std::vector<bool> blocked(grid.cost.size(), false); // find if a tile is blocked
    for (size_t i = 1; i < body.size(); i++)
    {
        blocked[grid.Index(body[i])] = true; // includes tail
    }

    Tile back{ body[0].x - dir.x, body[0].y - dir.y }; // head dir compared to dir
    Tile target = fruit;
    route = FindRoute(grid, blocked, body[0], fruit, back);
    Route toPower = FindRoute(grid, blocked, body[0], fruitTile, back);
    if (toPower.Found() && (!route.Found() || toPower.cost < route.cost))
    {
        route = toPower;
        target = fruitTile;
    }
    shortest = FindRoute(grid, blocked, body[0], target, back, false);
}

void Snake::HandleInput()
{
    // Make screen bigger
    if (IsKeyPressed(KEY_G))
    {
        tileSize = tileSize == 100 ? 80 : tileSize == 80 ? 50 : tileSize == 50 ? 40 : 100;
        Start();
    }
    if (IsKeyPressed(KEY_SPACE)) paused = !paused;
    if (gameEnded) return;

    if (aiTime > 0) return; // player cannot interfere with the AI

    // controls
    if (IsKeyPressed(KEY_UP) && dir.y == 0) nextDir = { 0, -1 };
    if (IsKeyPressed(KEY_DOWN) && dir.y == 0) nextDir = { 0, 1 };
    if (IsKeyPressed(KEY_LEFT) && dir.x == 0) nextDir = { -1, 0 };
    if (IsKeyPressed(KEY_RIGHT) && dir.x == 0) nextDir = { 1, 0 };
}

void Snake::Update(float dt)
{
    if (paused) return;
    if (gameEnded)
    {
        endTimer -= dt;
        if (endTimer <= 0) Start(); // reset screen
        return;
    }

    aiTime = std::max(0.0f, aiTime - dt);

    if (fruitTile.x < 0)
    {
        powerDelay -= dt;
        if (powerDelay <= 0) { fruitTile = FreeTile(); Plan(); }
    }

    stepTimer += dt;
    if (stepTimer >= STEP_TIME)
    {
        stepTimer = 0;
        Step();
    }
}

void Snake::Step()
{
    if (aiTime > 0)
    {
        Plan(); // replan before every AI move
        if (route.Found())
            nextDir = { route.tiles[0].x - body[0].x, route.tiles[0].y - body[0].y };
        else
        {
            // no path: cheapest safe move (straight wins ties); if none, normal game over
            const Tile dirs[] = { dir, {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
            int best = 99;
            for (Tile d : dirs)
            {
                Tile n = body[0] + d;
                bool reverse = d.x == -dir.x && d.y == -dir.y;
                if (!reverse && !Hits(n) && grid.Cost(n) < best) { best = grid.Cost(n); nextDir = d; }
            }
        }
    }
    dir = nextDir;

    Tile head = body[0] + dir;
    if (Hits(head)) { gameEnded = true; return; }

    Tile tail = body.back();
    for (size_t i = body.size() - 1; i > 0; i--) body[i] = body[i - 1];
    body[0] = head;

    if (head == fruitTile)
    {
        fruitTile = {};
        powerDelay = POWER_RESPAWN;
        aiTime = AI_DURATION; // also resets a running countdown
    }
    if (head == fruit)
    {
        body.push_back(tail);
        score++;
        fruit = {};
        fruit = FreeTile();
        if (fruit.x < 0) { fruitTile = {}; fruit = FreeTile(); }
        if (body.size() == grid.cost.size()) won = gameEnded = true;
    }
    Plan();
}