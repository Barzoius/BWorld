#include "../Public/WindowMaker.hpp"
#include "../Public/Window.hpp"

#include "GLFWWindow.hpp"
#include "SDLWindow.hpp"

std::unique_ptr<Window> create_window(
    WindowAPI api,
    uint32_t width,
    uint32_t height,
    const char* title)
{
    switch (api)
    {
        case WindowAPI::GLFW:
            return std::make_unique<GLFWWindow>(
                width, height, title
            );

        case WindowAPI::SDL:
            return std::make_unique<SDLWindow>(
                width, height, title
            );
    }

    return nullptr;

}