#include "maze.h"
#include <iostream>

Cell::Cell() : x(0), y(0), visited(false) { walls[0] = walls[1] = walls[2] = walls[3] = true; }
Cell::Cell(int a, int b) : x(a), y(b), visited(false) { walls[0] = walls[1] = walls[2] = walls[3] = true; }

Maze::Maze(int width, int height) : w(width), h(height)
{
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    grid.clear();
    grid.reserve(w * h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            grid.emplace_back(x, y);
}

int Maze::width() const { return w; }
int Maze::height() const { return h; }
int Maze::idx(int x, int y) const { return y * w + x; }

void Maze::resetCells()
{
    for (int i = 0; i < (int)grid.size(); ++i)
    {
        grid[i].visited = false;
        grid[i].walls[0] = grid[i].walls[1] = grid[i].walls[2] = grid[i].walls[3] = true;
    }
}

void Maze::removeWallBetween(int x1, int y1, int x2, int y2)
{
    Cell& a = grid[idx(x1, y1)];
    Cell& b = grid[idx(x2, y2)];
    int dx = b.x - a.x;
    int dy = b.y - a.y;
    if (dx == 1) { a.walls[1] = false; b.walls[3] = false; return; }
    if (dx == -1) { a.walls[3] = false; b.walls[1] = false; return; }
    if (dy == 1) { a.walls[2] = false; b.walls[0] = false; return; }
    if (dy == -1) { a.walls[0] = false; b.walls[2] = false; return; }
}

std::vector<Pos> Maze::neighbors(int x, int y) const
{
    std::vector<Pos> n;
    if (y > 0) n.push_back(Pos(x, y - 1));
    if (x + 1 < w) n.push_back(Pos(x + 1, y));
    if (y + 1 < h) n.push_back(Pos(x, y + 1));
    if (x > 0) n.push_back(Pos(x - 1, y));
    return n;
}

void Maze::printAscii() const
{
    for (int i = 0; i < w * 2 + 1; ++i) std::cout << '#';
    std::cout << '\n';
    for (int y = 0; y < h; ++y)
    {
        std::cout << '#';
        for (int x = 0; x < w; ++x)
        {
            const Cell& c = grid[idx(x, y)];
            std::cout << (c.walls[2] ? '_' : ' ');
            std::cout << (c.walls[1] ? '|' : ' ');
        }
        std::cout << '\n';
    }
}

Cell& Maze::cellAt(int x, int y) { return grid[idx(x, y)]; }
