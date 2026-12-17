# AI-Powered Snake

<img width="797" height="856" alt="Alogrithm Snake Game" src="https://github.com/user-attachments/assets/afcca3e5-f0b6-423b-a3e2-19fb114330ed" />

A Snake game made in C++ with raylib, featuring a weighted grid and a temporary AI autopilot.

## Features
- Human and AI gameplay
- Hotzones with tile costs from 1 to 5
- Score, game over, restart and resizable grid
- On-screen AI route and countdown

## Build and run
Requires C++17 or newer, Visual Studio and [raylib](https://www.raylib.com).

1. Clone the repository:

```bash
git clone https://github.com/DivineManome/snake-game.git
```

2. Open the project in Visual Studio.
3. Build and run.

## Controls
| Key | Action |
|---|---|
| Arrow keys | Move |
| Left Shift | Show route |
| G | Change grid size |
| Space | Pause |

## AI power-up
Eating the "AI" fruit gives the AI control for 10 seconds. Eating another resets the timer. Control then returns to the player.

## Pathfinding
The AI uses **Dijkstra's algorithm** because it finds the lowest-cost route on a weighted grid.

- Entering a tile costs 1 to 5.
- The snake's body and tail are obstacles.
- The snake cannot reverse or move diagonally.
- The route is recalculated before every move.
- If there is no path, the snake takes the cheapest safe move.

## Credits
- [raylib](https://www.raylib.com)
- Code written with help from Claude (Anthropic)

## License
This project is licensed under the MIT License.

## Author
Made by Divine Manome
