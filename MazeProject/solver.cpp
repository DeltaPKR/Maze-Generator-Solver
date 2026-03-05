#include "solver.h"
#include "utils.h"
#include "linked_list.h"
#include "queue.h"
#include "heap.h"
#include <limits>
#include <algorithm>
#include <cmath>
#include <iostream>

struct ANode
{
    int x;
    int y;
    int g;// cost from start
    int f;// g + h
    ANode() : x(0), y(0), g(0), f(0) {}
    ANode(int _x, int _y, int _g, int _f) : x(_x), y(_y), g(_g), f(_f) {}
    bool operator<(const ANode& other) const
    {
        // we want min-heap by f then g, so smaller f is less
        if (f != other.f) return f < other.f;
        return g < other.g;
    }
};

MazeSolver::MazeSolver(Maze& m) : maze(m) {}

inline bool MazeSolver::canMove(int x, int y, int nx, int ny) const
{
    if (nx < 0 || nx >= maze.width() || ny < 0 || ny >= maze.height()) return false;
    const Cell& c = maze.cellAt(x, y);
    int dx = nx - x;
    int dy = ny - y;
    if (dx == 1) return c.walls[1] == false;
    if (dx == -1) return c.walls[3] == false;
    if (dy == 1) return c.walls[2] == false;
    if (dy == -1) return c.walls[0] == false;
    return false;
}

// helper to reconstruct path from parent indices
static std::vector<Pos> reconstruct_path_from_parent(int start_idx, int goal_idx, const std::vector<int>& parent, int w)
{
    std::vector<Pos> path;
    if (goal_idx < 0) return path;
    int cur = goal_idx;
    while (cur != -1)
    {
        int x = cur % w;
        int y = cur / w;
        path.push_back(Pos(x, y));
        if (cur == start_idx) break;
        cur = parent[cur];
    }
    std::reverse(path.begin(), path.end());
    // if not start return empty
    if (path.empty()) return path;
    if (path.front().x != (start_idx % w) || path.front().y != (start_idx / w)) return std::vector<Pos>();
    return path;
}

// A* 
std::vector<Pos> MazeSolver::solveAStar() // g = cost of path from start to v (v is the cell) h = length of path from v to finish
{
    const int W = maze.width();
    const int H = maze.height();
    const int N = W * H;
    const int start_idx = idx(0, 0);
    const int goal_idx = idx(W - 1, H - 1);

    const int INF = std::numeric_limits<int>::max() / 4;
    std::vector<int> g(N, INF);
    std::vector<int> parent(N, -1);
    std::vector<char> closed(N, 0);

    auto heuristic = [&](int x, int y)->int
        {
            // Manhattan:)
            return std::abs((W - 1) - x) + std::abs((H - 1) - y);
        };

    BinaryHeap<ANode> open;
    g[start_idx] = 0;
    open.push(ANode(0, 0, 0, heuristic(0, 0)));
    while (!open.empty())
    {
        ANode cur = open.top();
        open.pop();
        int cx = cur.x;
        int cy = cur.y;
        int cidx = idx(cx, cy);
        if (closed[cidx]) continue;
        closed[cidx] = 1;
        if (cidx == goal_idx) break;

        // neighbors
        const int dxs[4] = { 0, 1, 0, -1 };
        const int dys[4] = { -1,0,1,0 };
        for (int k = 0; k < 4; ++k)
        {
            int nx = cx + dxs[k];
            int ny = cy + dys[k];
            if (!canMove(cx, cy, nx, ny)) continue;
            int nidx = idx(nx, ny);
            if (closed[nidx]) continue;
            int tentative_g = g[cidx] + 1; // all edges weight 1
            if (tentative_g < g[nidx])
            {
                g[nidx] = tentative_g;
                parent[nidx] = cidx;
                int f = tentative_g + heuristic(nx, ny);
                open.push(ANode(nx, ny, tentative_g, f));
            }
        }
    }

    if (g[goal_idx] >= INF) return std::vector<Pos>();
    return reconstruct_path_from_parent(start_idx, goal_idx, parent, W);
}

// left-hand rule
std::vector<Pos> MazeSolver::solveLeftHand()
{
    int W = maze.width();
    int H = maze.height();
    int sx = 0, sy = 0;
    int gx = W - 1, gy = H - 1;
    int cx = sx, cy = sy;

    // orientation: 0=up,1=right,2=down,3=left
    int dir = 1;
    std::vector<Pos> path;
    path.reserve(W * H * 2);
    path.push_back(Pos(cx, cy));

    // To avoid infinite loops i use visited counter cap
    int step_limit = W * H * 100;
    int steps = 0;

    while (!(cx == gx && cy == gy) && steps < step_limit)
    {
        ++steps;
        int left_dir = (dir + 3) % 4;
        int straight_dir = dir;
        int right_dir = (dir + 1) % 4;
        int back_dir = (dir + 2) % 4;

        int dirs[4] = { left_dir, straight_dir, right_dir, back_dir };
        bool moved = false;
        for (int i = 0; i < 4; ++i)
        {
            int d = dirs[i];
            int nx = cx + (d == 1 ? 1 : (d == 3 ? -1 : 0));
            int ny = cy + (d == 2 ? 1 : (d == 0 ? -1 : 0));
            if (canMove(cx, cy, nx, ny))
            {
                // move and update orientation: if moved to left_dir new dir=left_dir, etc.
                dir = d;
                cx = nx;
                cy = ny;
                path.push_back(Pos(cx, cy));
                moved = true;
                break;
            }
        }
        if (!moved) break; // fully enclosed
    }

    if (cx == gx && cy == gy) return path;
    return std::vector<Pos>();
}

// dead-end filling
std::vector<Pos> MazeSolver::solveDeadEndFilling()
{
    int W = maze.width();
    int H = maze.height();
    int N = W * H;
    int start_idx = idx(0, 0);
    int goal_idx = idx(W - 1, H - 1);

    // compute degree = number of open neighbors for each cell
    std::vector<int> degree(N, 0);
    for (int y = 0; y < H; ++y)
    {
        for (int x = 0; x < W; ++x)
        {
            int i = idx(x, y);
            int deg = 0;
            if (canMove(x, y, x + 1, y)) ++deg;
            if (canMove(x, y, x - 1, y)) ++deg;
            if (canMove(x, y, x, y + 1)) ++deg;
            if (canMove(x, y, x, y - 1)) ++deg;
            degree[i] = deg;
        }
    }

    // filled marks turned into wall cells
    std::vector<char> filled(N, 0);

    LinkedList<int> frontier;
    for (int i = 0; i < N; ++i)
    {
        if (i == start_idx || i == goal_idx) continue;
        if (degree[i] == 1) frontier.push_back(i);
    }

    while (frontier.size() > 0)
    {
        int cur = frontier.pop_front();
        if (filled[cur]) continue;
        if (cur == start_idx || cur == goal_idx) continue;
        if (degree[cur] != 1) continue;
        // mark as filled
        filled[cur] = 1;

        // find neighbor that is still open and not filled, decrement its degree
        int x = cur % W;
        int y = cur / W;
        const int dxs[4] = { 0,1,0,-1 };
        const int dys[4] = { -1,0,1,0 };
        for (int k = 0; k < 4; ++k)
        {
            int nx = x + dxs[k];
            int ny = y + dys[k];
            if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
            int nidx = idx(nx, ny);
            if (filled[nidx]) continue;
            if (canMove(x, y, nx, ny))
            {
                degree[nidx] -= 1;
                if (nidx != start_idx && nidx != goal_idx && degree[nidx] == 1)
                    frontier.push_back(nidx);
            }
        }
    }

    // now remaining unfilled cells form corridors; run BFS over unfilled to find a path
    std::vector<int> parent(N, -1);
    Queue<int> q;
    std::vector<char> seen(N, 0);
    if (!filled[start_idx]) {
        q.push(start_idx);
        seen[start_idx] = 1;
    }
    while (!q.empty())
    {
        int cur = q.pop();
        if (cur == goal_idx) break;
        int cx = cur % W;
        int cy = cur / W;
        const int dxs[4] = { 0,1,0,-1 };
        const int dys[4] = { -1,0,1,0 };
        for (int k = 0; k < 4; ++k)
        {
            int nx = cx + dxs[k];
            int ny = cy + dys[k];
            if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
            int nidx = idx(nx, ny);
            if (filled[nidx]) continue;
            if (seen[nidx]) continue;
            if (!canMove(cx, cy, nx, ny)) continue;
            seen[nidx] = 1;
            parent[nidx] = cur;
            q.push(nidx);
        }
    }

    if (!seen[goal_idx]) return std::vector<Pos>();
    return reconstruct_path_from_parent(start_idx, goal_idx, parent, W);
}

void MazeSolver::printMazeWithPath(const std::vector<Pos>& path) const
{
    int W = maze.width();
    int H = maze.height();
    int N = W * H;
    std::vector<char> onpath(N, 0);
    for (size_t i = 0; i < path.size(); ++i)
    {
        int pidx = path[i].y * W + path[i].x;
        onpath[pidx] = 1;
    }

    for (int i = 0; i < W * 2 + 1; ++i) std::cout << '#';
    std::cout << '\n';
    for (int y = 0; y < H; ++y)
    {
        std::cout << '#';
        for (int x = 0; x < W; ++x)
        {
            const Cell& c = maze.cellAt(x, y);
            int i = y * W + x;
            char bottom = (c.walls[2] ? '_' : ' ');
            char right = (c.walls[1] ? '|' : ' ');
            if (onpath[i])
            {
                std::cout << '*';
                std::cout << right;
            }
            else
            {
                std::cout << bottom;
                std::cout << right;
            }
        }
        std::cout << '\n';
    }
}
