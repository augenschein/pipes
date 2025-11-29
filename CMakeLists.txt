cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 17)

project(pipes_project)

find_package(SFML 2.5...2.6 REQUIRED COMPONENTS
    window
    graphics
    system
)

set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL 1.1 REQUIRED)

find_package(glm REQUIRED)

add_executable(compile compile.cpp)

add_executable(pipes
    main.cpp
    window.cpp
    random.cpp
    scene.cpp
    grid.cpp
    pipe.cpp
    model.cpp
    material.cpp
    render.cpp
)

target_include_directories(pipes PUBLIC
    ${SFML_INCLUDE_DIR}
    ${OPENGL_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
)

target_link_libraries(pipes
    OpenGL::GL
    OpenGL::GLU
    sfml-window
    sfml-graphics
    sfml-system
)

install(TARGETS pipes)
