#pragma once

#include <cstddef>

constexpr static size_t maxX = 17,
                        maxY = 17,
                        maxZ =  9;

constexpr static size_t centerX =  8,
                        centerY =  8,
                        centerZ =  4;

class Grid
{
private:

    bool _occupied[maxX][maxY][maxZ]{};

public:

    void setCell(size_t x, size_t y, size_t z);
    bool getCell(size_t x, size_t y, size_t z) const;
};
