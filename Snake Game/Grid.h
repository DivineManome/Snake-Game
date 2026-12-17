#pragma once
#include <vector>
#include <algorithm>
#include <cstdlib>

struct Tile
{
    int x = -1, y = -1;
    // operators for equals, not equals and +
    // == checks if two tiles are at the same spot
    // != checks if two tiles are different
    bool operator==(const Tile& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Tile& o) const { return !(*this == o); }
    Tile operator+(const Tile& o) const { return { x + o.x, y + o.y }; }
};

// Weighted grid: every tile stores a traversal cost from 1 to 5
struct Grid
{
    int cols = 0, rows = 0;
    std::vector<int> cost;

    void Reset(int c, int r) { cols = c; rows = r; cost.assign(c * r, 1); }
    bool Inside(Tile c) const { return c.x >= 0 && c.y >= 0 && c.x < cols && c.y < rows; }
    int Index(Tile c) const { return c.y * cols + c.x; }
    int Cost(Tile c) const { return cost[Index(c)]; }

    // passes a center variable and looks through the grid to see if the coordinate (x,y) is near the center of the heat map
    // every tile gets checked and sees how far it is from the center that we pass in
    void AddHotzone(Tile center)
    {
        // adds for each row
        for (int y = 0; y < rows; y++)
        {
            // adds for each column
            for (int x = 0; x < cols; x++)
            {
                int heat = 5 - std::abs(x - center.x) - std::abs(y - center.y);
                int& c = cost[Index({ x, y })];
                c = std::max(c, heat);
            }
        }
    }
};
