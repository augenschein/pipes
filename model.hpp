#pragma once

#include <GL/gl.h>

struct Model
{
    GLsizei   vertices_size;
    GLfloat  *vertices;
    GLsizei   normals_size;
    GLfloat  *normals;
    GLsizei   indices_size;
    GLushort *indices;
};

extern Model models[];
