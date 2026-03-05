#ifndef UTILS_H
#define UTILS_H

#include <chrono>
#include <random>

inline unsigned get_seed()
{
    return static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
}

#endif
