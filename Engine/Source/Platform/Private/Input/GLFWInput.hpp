#pragma once

#include <GLFW/glfw3.h>

#include "Input/Input.hpp"

#include "Input/Keyboard.hpp"
#include "Input/Mouse.hpp"


class GLFWInput : public Input
{
public:
    explicit GLFWInput(GLFWwindow* window, bool, bool, bool);


    Keyboard& get_keyboard()             override;
    Mouse&    get_mouse()                override;
    void      update()                   override;
    Key       translate_key(int)         override;

private:
    void set_callbacks();
private:
    static void s_keyboard_callback(GLFWwindow*, int, int, int, int);

    static void s_mouse_move_callback(GLFWwindow*, double, double);
    static void s_mouse_buttons_callback(GLFWwindow*, int, int, int);
    static void s_mouse_wheel_callback(GLFWwindow*, double, double);
    static void s_mouse_enter_callback(GLFWwindow*, int);

private:
    GLFWwindow* m_window;
    Keyboard    m_keyboard;
    Mouse       m_mouse;

    bool        has_keyboard;
    bool        has_mouse;
    bool        has_joystick;
};