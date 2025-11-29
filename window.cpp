#include "window.hpp"

#include <SFML/System/Sleep.hpp>

static sf::ContextSettings settings(24, 0, 4, 1, 1);

Window::Window()
: sf::Window(sf::VideoMode::getDesktopMode(), "Pipes",
             sf::Style::Fullscreen, settings)
{
    setVerticalSyncEnabled(true);
    setMouseCursorVisible(false);
    setActive();
}

void
Window::restart()
{
    const auto size = getSize();
    _scene = std::make_unique<Scene>(size.x, size.y);
}

void
Window::run()
{
    while (true)
    {
        sf::Event event;
        while (pollEvent(event))
        {
            switch (event.type)
            {
                case sf::Event::Closed:
                    return;
                case sf::Event::KeyPressed:
                    if (event.key.code == sf::Keyboard::Key::Escape)
                        return;
                break;
                case sf::Event::Resized:
                    restart();
                break;
                default: ;
            }
        }

        sf::sleep(sf::seconds(0.05f));

        if (!_scene->step())
            restart();

        display();
    }
}
