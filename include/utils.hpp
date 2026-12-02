#pragma once

#include <random>

// singleton random number generator
inline std::mt19937& rng() {
    static std::mt19937 engine(std::random_device{}());
    return engine;
}

inline int randInt(int low, int high) {
    return std::uniform_int_distribution<int>(low, high)(rng());
}
