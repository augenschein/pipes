#include "grid.hpp"

void
Grid::setCell(size_t x, size_t y, size_t z)
{
    _occupied[x][y][z] = true;
}

bool
Grid::getCell(size_t x, size_t y, size_t z) const
{
    if (x >= maxX || y >= maxY || z >= maxZ)
        return true;

    return _occupied[x][y][z];
}
