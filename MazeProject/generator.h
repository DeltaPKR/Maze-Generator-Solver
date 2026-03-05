#ifndef GENERATOR_H
#define GENERATOR_H

#include "maze.h"

class MazeGenerator
{
public:
    virtual ~MazeGenerator() {}
    virtual void generate(Maze& maze, bool animate = false, int delay_ms = 10) = 0;
};

#endif
