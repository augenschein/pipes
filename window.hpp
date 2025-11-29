#pragma once

#include "scene.hpp"

#include <SFML/Window/Window.hpp>
#include <SFML/Window/Event.hpp>

#include <memory>

class Window
: public sf::Window
{
private:

    std::unique_ptr<Scene> _scene;

    void restart();

public:

    Window();

    void run();
};
