#ifndef MAZE_H
#define MAZE_H

#include <vector>

struct Pos { int x; int y; Pos() : x(0), y(0) {} Pos(int a, int b) :x(a), y(b) {} };

struct Cell
{
    int x, y;
    bool walls[4]; // up right down left
    bool visited;
    Cell();
    Cell(int a, int b);
};

class Maze
{
public:
    Maze(int w = 40, int h = 20);
    int width() const;
    int height() const;
    int idx(int x, int y) const;
    void resetCells();
    void removeWallBetween(int x1, int y1, int x2, int y2);
    std::vector<Pos> neighbors(int x, int y) const;
    void printAscii() const;
    Cell& cellAt(int x, int y);

private:
    int w, h;
    std::vector<Cell> grid;
};

#endif
