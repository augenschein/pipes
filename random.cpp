#include "random.hpp"

#include <random>

size_t
RandomSize(const size_t max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<size_t> distrib(0, SIZE_MAX);

    return distrib(gen) % max;
}
