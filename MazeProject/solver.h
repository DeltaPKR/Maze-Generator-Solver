#ifndef SOLVER_H
#define SOLVER_H

#include <vector>
#include "maze.h"
#include "linked_list.h"
#include "queue.h"
#include "heap.h"

class MazeSolver
{
public:
    MazeSolver(Maze& m);

    // return path as vector of Pos from start to goal, if not found returns empty vector
    std::vector<Pos> solveAStar();
    std::vector<Pos> solveLeftHand();
    std::vector<Pos> solveDeadEndFilling();

    // helper to print maze with path overlay (marked by *)
    void printMazeWithPath(const std::vector<Pos>& path) const;

private:
    Maze& maze;

    inline int idx(int x, int y) const { return maze.idx(x, y); }
    inline bool canMove(int x, int y, int nx, int ny) const;
};

#endif
