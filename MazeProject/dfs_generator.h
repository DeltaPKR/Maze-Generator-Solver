#ifndef DFS_GENERATOR_H
#define DFS_GENERATOR_H

#include "generator.h"

class DFSGenerator : public MazeGenerator
{
public:
    DFSGenerator() {}
    virtual void generate(Maze& maze, bool animate = false, int delay_ms = 10) override;
};

#endif
