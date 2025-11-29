Pipes
=====

Introduction
------------

An implementation of the well-known pipes screensaver. It is implemented in
such a way that it should be able to run on late 90s hardware with OpenGL
support.

![Screen filled with pipes](screenshot.jpg)

Features:

- Multiple pipes at once
- Multiple color schemes
- No intersections
- Proper elbow sections

Building (From Source)
----------------------

Requirements:

- C++17 compiler (tested with GCC 11)
- CMake 3.20
- SFML 2.5 or higher (but not 3.0 or higher)
- OpenGL 1.1

Compiling:

    mkdir build
    cd build/
    cmake -DCMAKE_BUILD_TYPE=Release ..
    make -jN # N = number of threads to use

Installing:

    sudo make install

Usage
-----

    pipes

Pressing Escape closes the program.

License
-------

See [COPYING.txt](COPYING.txt)

--------
(c)2025 Steffen Neumann
