#include "scene.hpp"
#include "random.hpp"
#include "render.hpp"
#include "material.hpp"

// find a random position at a given z and away from the grid's boundaries
glm::vec3
Scene::randomPosition(const size_t z)
{
    const size_t x = RandomSize(maxX - 2) + 1;
    const size_t y = RandomSize(maxY - 2) + 1;

    return glm::vec3(x, y, z);
}

Scene::Scene(unsigned int width, unsigned int height)
{
    Render::init(width, height);

    // generate 3 - 5 pipes with current parameters
    // and place them evenly at different heights
    const size_t minPipes = Pipe::number - 2;
    const size_t number = (minPipes) + RandomSize(minPipes);
    const size_t div = maxZ / number; // difference in height for even spacing
    size_t palette = RandomSize(Material::paletteNumber);

    // do not immediately repeat palette
    if (palette == lastPalette)
        palette = (palette + 1) % Material::paletteNumber;

    lastPalette = palette;

    for (size_t i = 0; i < number; ++i)
        _pipes.emplace_back(_grid, randomPosition(div * i), Pipe::number * palette + i);
}

bool
Scene::step()
{
    bool res = false;
    
    for (auto& pipe : _pipes)
    {
        res += pipe.step();
        Render::render(pipe);
    }

    return res;
}
