#include "prim_generator.h"
#include "linked_list.h"
#include "utils.h"
#include <vector>
#include <random>
#include <chrono>
#include <thread>

struct Edge 
{ 
    int x1, y1, x2, y2; 
    Edge(int a, int b, int c, int d) : x1(a), y1(b), x2(c), y2(d) {} 
};

void PrimGenerator::generate(Maze& maze, bool animate, int delay_ms)
{
    maze.resetCells();
    int w = maze.width(), h = maze.height();
    unsigned seed = get_seed();
    std::mt19937 rng(seed);

    int sx = (w > 0) ? (rng() % w) : 0;
    int sy = (h > 0) ? (rng() % h) : 0;
    maze.cellAt(sx, sy).visited = true;

    LinkedList<Edge> frontier;
    std::vector<Pos> nb = maze.neighbors(sx, sy);
    for (int i = 0; i < (int)nb.size(); ++i)
        frontier.push_back(Edge(sx, sy, nb[i].x, nb[i].y));

    while (frontier.size() > 0)
    {
        std::uniform_int_distribution<int> dist(0, frontier.size() - 1);
        int id = dist(rng);
        Edge e = frontier.pop_at(id);

        if (!maze.cellAt(e.x2, e.y2).visited)
        {
            maze.removeWallBetween(e.x1, e.y1, e.x2, e.y2);
            maze.cellAt(e.x2, e.y2).visited = true;

            std::vector<Pos> newnb = maze.neighbors(e.x2, e.y2);
            for (int j = 0; j < (int)newnb.size(); ++j)
            {
                Pos p = newnb[j];
                if (!maze.cellAt(p.x, p.y).visited)
                    frontier.push_back(Edge(e.x2, e.y2, p.x, p.y));
            }
            if (animate)
            {
                maze.printAscii();
                std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
            }
        }
    }
}
