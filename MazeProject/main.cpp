#include <iostream>
#include <string>
#include <cstdlib>
#include "maze.h"
#include "generator.h"
#include "dfs_generator.h"
#include "prim_generator.h"
#include "solver.h"

int main(int argc, char** argv)
{
    std::string algo = "dfs";
    int w = 40;
    int h = 20;
    std::string mode = "deadend";
    int delay_ms = 10;

    if (argc >= 2) algo = argv[1];
    if (argc >= 3) w = std::atoi(argv[2]);
    if (argc >= 4) h = std::atoi(argv[3]);
    if (argc >= 5) mode = argv[4];
    if (argc >= 6) delay_ms = std::atoi(argv[5]);

    if (w < 2) w = 2;
    if (h < 2) h = 2;

    Maze mz(w, h);
    MazeGenerator* gen = nullptr;

    if (algo == "dfs")
    {
        gen = new DFSGenerator();
    }
    else if (algo == "prim")
    {
        gen = new PrimGenerator();
    }
    else
    {
        gen = new DFSGenerator();
    }

    bool animate = (mode == "anim" || mode == "animate");
    gen->generate(mz, animate, delay_ms);

    if (mode == "astar" || mode == "left" || mode == "deadend")
    {
        MazeSolver solver(mz);
        std::vector<Pos> path;
        if (mode == "astar") path = solver.solveAStar();
        else if (mode == "left") path = solver.solveLeftHand();
        else if (mode == "deadend") path = solver.solveDeadEndFilling();

        if (path.empty())
        {
            std::cout << "No path found\n";
            mz.printAscii();
        }
        else
        {
            solver.printMazeWithPath(path);
            std::cout << "Path length: " << path.size() << '\n';
        }
    }
    else
    {
        mz.printAscii();
    }

    delete gen;
    return 0;
}
