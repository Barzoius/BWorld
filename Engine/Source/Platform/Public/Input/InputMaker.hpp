#pragma once

#include <memory>

class Input;
class Window;

enum class InputAPI
{
    GLFW
    // SDL
};

std::unique_ptr<Input> create_input(
    InputAPI api,
    Window&  win,
    bool     keyboard,
    bool     mouse,
    bool     joystick
);