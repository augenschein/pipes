#include "render.hpp"
#include "random.hpp"

#include "material.hpp"

#include <GL/gl.h>
#include <GL/glu.h>

void
Render::init(unsigned int width, unsigned int height)
{
    glViewport(0, 0, width, height);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CW);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glLightfv(GL_LIGHT0, GL_AMBIENT,  &(glm::vec4( 0.1, 0.1, 0.1, 0)[0]));
    glLightfv(GL_LIGHT0, GL_POSITION, &(glm::vec4(-2.0, 1.0, 1.0, 0)[0]));
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  &(glm::vec4( 1.0, 1.0, 1.0, 0)[0]));

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // find a random position directly in front and look at the center
    const GLfloat eyeY = static_cast<int>(RandomSize(maxY + 4)) - 2;
    glScalef(-1.0f, 1.0f, 1.0f);
    gluLookAt(     -1,    eyeY, centerZ,
              centerX, centerY, centerZ,
                    0,       0,       1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const GLfloat ratio = static_cast<GLfloat>(width) /
                          static_cast<GLfloat>(height);
    gluPerspective(90.0f, ratio, 0.1f, 100.0f);
}

void
Render::render(const Pipe& pipe)
{
    if (pipe._element == PipeElement::None || pipe._delay > 0)
        return;

    materials[pipe._materialIndex].use();

    glMatrixMode(GL_MODELVIEW);

    // use the pipe's transformation matrix in OpenGL
    glPushMatrix();
    glMultMatrixf(&pipe._transform[0][0]);

    render(models[static_cast<size_t>(pipe._element)]);

    glPopMatrix();
}

void
Render::render(const Model& model)
{
    glVertexPointer(3, GL_FLOAT, 0, model.vertices);
    glNormalPointer(   GL_FLOAT, 0, model.normals );

    glDrawElements(GL_TRIANGLES,      model.indices_size,
                   GL_UNSIGNED_SHORT, model.indices     );
}
