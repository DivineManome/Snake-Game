#pragma once
#include "Grid.h"

// public member route
struct Route
{
    std::vector<Tile> tiles; // start not included
    int cost = 0;            // sum of the costs of entered tiles
    bool Found() const { return !tiles.empty(); }
};

Route FindRoute(const Grid& grid, const std::vector<bool>& blocked, Tile start,Tile goal, Tile forbiddenFirst, bool useCosts = true);
