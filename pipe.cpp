#include "pipe.hpp"
#include "random.hpp"

#include <glm/ext/matrix_transform.hpp>

static constexpr glm::vec3 vecForward(0.0f, 0.0f, 1.0f);

// I wrote these manually to avoid rounding errors in the matrix
static constexpr glm::mat4 matBend =
{
    0.0f, 0.0f,-1.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};

static constexpr glm::mat4 matTurn =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f,-1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};

glm::vec3
Pipe::position() const
{
    return glm::vec3(_transform[3][0], _transform[3][1], _transform[3][2]);
}

void
Pipe::peek()
{
    auto temp = glm::translate(_transform, vecForward);
    _peek = glm::vec3(temp[3][0], temp[3][1], temp[3][2]);
}

void
Pipe::forward()
{
    _transform = glm::translate(_transform, vecForward);
}

void
Pipe::bend()
{
    _transform *= matBend;
}

void
Pipe::turn()
{
    _transform *= matTurn;
}

void
Pipe::randomTurn()
{
    for (size_t i = RandomSize(4) + 1; i < 4; ++i)
        turn();
}

static const unsigned char delays[Pipe::number] =
{
    16,
    32,
    64,
   128,
   255
};

Pipe::Pipe(Grid& grid, const glm::vec3& pos, const unsigned char index)
: _grid(grid)
, _transform(1.0f)
, _stiffness(RandomSize(maxStiffness))
, _materialIndex(index)
{
    _delay = delays[index % number];    

    _transform = glm::translate(_transform, pos);
    bend();
    randomTurn(); 

    setCell(position());

    peek();
    setCell(_peek);
}

bool
Pipe::getCell(const glm::vec3& pos) const
{
    return _grid.getCell(pos.x, pos.y, pos.z);
}

void
Pipe::setCell(const glm::vec3& pos)
{
    _grid.setCell(pos.x, pos.y, pos.z);
}

bool
Pipe::step()
{
    if (_delay > 0)
    {
        --_delay;
        return true;
    }

    if (_isFinished)
    {
        _element = PipeElement::None;
        return false;
    }

    forward();

    peek();

    glm::mat4 straight = _transform;
    bool isStraight = false;

    if (!getCell(_peek))
    {
        isStraight = true;

        // skip any bends with 60% chance
        if (RandomSize(maxStiffness) < _stiffness)
        {
            setCell(_peek);
            _element = PipeElement::Straight;
            return true;
        }
    }

    bend();

    // rotate a random number of times before checking to ensure
    // even distribution
    randomTurn();

    for (int i = 0; i < 4; ++i)
    {
        turn();
        peek();

        if (!getCell(_peek))
        {
            setCell(_peek);
            _element = RandomSize(2) < 1
                            ? PipeElement::Elbow
                            : PipeElement::Joint;
            return true;
        }
    }

    _transform = straight;

    if (isStraight)
    {
        peek();
        setCell(_peek);
        _element = PipeElement::Straight;
        return true;
    }

    // stop when there is no way to go on
    _isFinished = true;
    _element = PipeElement::End;
    return false;
}
