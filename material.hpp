#pragma once

#include "pipe.hpp"

#include <glm/vec4.hpp>
#include <GL/gl.h>

class Material
{
private:

    glm::vec4 _diffuse;
    glm::vec4 _specular;
    GLfloat   _shininess;
    GLfloat   _ambient;

public:

    static constexpr size_t paletteNumber = 4;

    constexpr
    Material(const glm::vec4& diffuse,
             const glm::vec4& specular,
             const GLfloat shininess,
             const GLfloat ambient)
    : _diffuse(diffuse)
    , _specular(specular)
    , _shininess(shininess)
    , _ambient(ambient)
    {}

    void use() const;
};

static constexpr Material materials[Material::paletteNumber * Pipe::number]
{
    Material({1.0, 0.0, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // red
    Material({1.0, 0.4, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // orange
    Material({1.0, 0.8, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // yellow
    Material({0.3, 0.0, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // wine
    Material({1.0, 0.6, 0.3, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // beige

    Material({0.2, 1.0, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // lime
    Material({0.0, 0.3, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // green
    Material({0.3, 0.3, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // olive
    Material({0.0, 0.8, 0.3, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // olive
    Material({0.3, 0.1, 0.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // brown

    Material({0.0, 0.0, 0.5, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // navy
    Material({0.0, 0.4, 0.4, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // cyan
    Material({0.2, 0.2, 0.4, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // purple
    Material({0.0, 0.3, 1.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // sky
    Material({0.4, 0.5, 1.0, 0.0}, {1.0, 1.0, 1.0, 0.0}, 20.0, 1.0), // blueish

    Material({0.6, 0.4, 0.0, 0.0}, {1.0, 1.0, 0.2, 0.0}, 50.0, 0.5), // gold
    Material({0.6, 0.6, 0.6, 0.0}, {1.0, 1.0, 1.0, 0.0}, 50.0, 0.5), // silver
    Material({0.6, 0.2, 0.0, 0.0}, {1.0, 0.8, 0.2, 0.0}, 50.0, 0.5), // bronze
    Material({0.8, 0.1, 0.0, 0.0}, {1.0, 1.0, 1.5, 0.0}, 50.0, 1.0), // ruby
    Material({0.8, 0.8, 1.0, 0.0}, {0.0, 1.0, 0.0, 0.0}, 20.0, 0.5)  // pearl
};
