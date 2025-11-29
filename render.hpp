#pragma once

#include "pipe.hpp"
#include "model.hpp"

class Render
{
public:

    static void init(unsigned int width, unsigned int height);
    static void render(const Pipe& pipe);
    static void render(const Model& model);
};
