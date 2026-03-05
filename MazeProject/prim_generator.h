#ifndef PRIM_GENERATOR_H
#define PRIM_GENERATOR_H

#include "generator.h"

class PrimGenerator : public MazeGenerator
{
public:
    PrimGenerator() {}
    virtual void generate(Maze& maze, bool animate = false, int delay_ms = 10) override;
};

#endif
