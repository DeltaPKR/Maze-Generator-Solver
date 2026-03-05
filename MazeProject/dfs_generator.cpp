#include "dfs_generator.h"
#include "utils.h"
#include "stack.h"
#include <vector>
#include <random>
#include <algorithm>
#include <thread>
#include <chrono>

void DFSGenerator::generate(Maze& maze, bool animate, int delay_ms)
{
    maze.resetCells();
    unsigned seed = get_seed();
    std::mt19937 rng(seed);

    struct Frame { int x; int y; };

    Stack<Frame> stack;
    stack.push(Frame{ 0,0 });
    maze.cellAt(0, 0).visited = true;

    while (!stack.empty())
    {
        Frame cur = stack.top();
        int x = cur.x, y = cur.y;
        std::vector<Pos> nb = maze.neighbors(x, y);
        std::shuffle(nb.begin(), nb.end(), rng);

        bool moved = false;
        for (int i = 0; i < (int)nb.size(); ++i)
        {
            Pos p = nb[i];
            if (!maze.cellAt(p.x, p.y).visited)
            {
                maze.removeWallBetween(x, y, p.x, p.y);
                maze.cellAt(p.x, p.y).visited = true;
                stack.push(Frame{ p.x, p.y });
                moved = true;
                if (animate)
                {
                    maze.printAscii();
                    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
                }
                break;
            }
        }
        if (!moved) stack.pop();
    }
}
