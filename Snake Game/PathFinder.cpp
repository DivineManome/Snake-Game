#include "Pathfinder.h"
#include <climits>
#include <functional>
#include <queue>
#include <utility>

// runs every step
// for ai
Route FindRoute(const Grid& grid, const std::vector<bool>& blocked, Tile start, Tile goal, Tile forbiddenFirst, bool useCosts)
{
	Route route;
	if (!grid.Inside(goal) || blocked[grid.Index(goal)]) return route;

	const Tile dirs[4] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
	std::vector<int> dist(grid.cost.size(), INT_MAX), parent(grid.cost.size(), -1);
	typedef std::pair<int, int> Entry; // (distance, tile index)
	std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;

	int s = grid.Index(start), g = grid.Index(goal);
	dist[s] = 0;
	open.push({ 0, s });

	while (!open.empty())
	{
		int d = open.top().first, cur = open.top().second;
		open.pop();
		if (d > dist[cur]) continue; // outdated entry
		if (cur == g) break;

		Tile c{ cur % grid.cols, cur / grid.cols };
		for (Tile step : dirs)
		{
			Tile n = c + step;
			if (!grid.Inside(n) || blocked[grid.Index(n)]) continue;
			if (cur == s && n == forbiddenFirst) continue;

			int ni = grid.Index(n);
			int nd = d + (useCosts ? grid.Cost(n) : 1);
			if (nd < dist[ni])
			{
				dist[ni] = nd;
				parent[ni] = cur;
				open.push({ nd, ni });
			}
		}
	}

	if (dist[g] == INT_MAX) return route;

	for (int i = g; i != s; i = parent[i])
	{
		Tile c{ i % grid.cols, i / grid.cols };
		route.tiles.push_back(c);
		route.cost += grid.Cost(c);
	}
	std::reverse(route.tiles.begin(), route.tiles.end());
	return route;
}
