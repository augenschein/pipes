#pragma once

#include "grid.hpp"

#include <glm/mat4x4.hpp>

enum class PipeElement
: unsigned char
{
    None,
    Start,
    Straight,
    Elbow,
    Joint,
    End
};

class Pipe
{
    friend class Render;

private:

    Grid&     _grid;
    glm::mat4 _transform;
    glm::vec3 _peek;
    bool      _isFinished = false;

    unsigned char _delay;
    unsigned char _stiffness;
    unsigned char _materialIndex;

    PipeElement _element = PipeElement::Start;

    glm::vec3 position() const;
    void peek();
    void forward();
    void bend();
    void turn();
    void randomTurn();

    bool getCell(const glm::vec3& pos) const;
    void setCell(const glm::vec3& pos);

public:

    static constexpr size_t number = 5, maxStiffness = 32;

    Pipe(Grid& grid, const glm::vec3& pos, const unsigned char index);

    bool step();
};
