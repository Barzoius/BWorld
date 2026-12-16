#pragma once

#include <memory>

class Window;

enum class WindowAPI
{
    GLFW,
    SDL
};

std::unique_ptr<Window> create_window(
    WindowAPI api,
    uint32_t width,
    uint32_t height,
    const char* title
);
