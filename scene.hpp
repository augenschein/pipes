#pragma once

#include "grid.hpp"
#include "pipe.hpp"

#include <vector>

class Scene
{
private:

    std::vector<Pipe> _pipes;
    Grid _grid;
    inline static size_t lastPalette = SIZE_MAX;

    static glm::vec3 randomPosition(const size_t z);

public:

    Scene(unsigned int width, unsigned int height);
    Scene(const Scene&) = delete;
    Scene& operator =(const Scene&) = delete;

    bool step();
};
