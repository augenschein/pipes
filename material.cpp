#include "material.hpp"

void
Material::use() const
{
    glMaterialfv(GL_FRONT, GL_DIFFUSE,   &_diffuse[0]);
    glMaterialfv(GL_FRONT, GL_AMBIENT,   &(_diffuse * _ambient)[0]);
    glMaterialfv(GL_FRONT, GL_SPECULAR,  &_specular[0]);
    glMaterialf (GL_FRONT, GL_SHININESS, _shininess);
}
