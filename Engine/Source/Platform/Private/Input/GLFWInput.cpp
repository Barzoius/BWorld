#include "GLFWInput.hpp"


GLFWInput::GLFWInput(GLFWwindow* window, bool kbd, bool mouse, bool jstick)
: m_window(window)
{
    glfwSetWindowUserPointer(m_window, this);

    if(kbd)    has_keyboard = true;
    if(mouse)  has_mouse    = true;
    if(jstick) has_joystick = true;

    set_callbacks();

}


Keyboard & GLFWInput::get_keyboard()   
{
    return m_keyboard;
}   

Mouse & GLFWInput::get_mouse()    
{
    return m_mouse;
}    

void GLFWInput::update()    
{

}   

void GLFWInput::set_callbacks()
{
    if(has_keyboard)
        glfwSetKeyCallback(m_window, s_keyboard_callback);
    if(has_mouse)
    {
        glfwSetCursorPosCallback(m_window, s_mouse_move_callback);
        glfwSetMouseButtonCallback(m_window, s_mouse_buttons_callback);
        glfwSetScrollCallback(m_window, s_mouse_wheel_callback);
        glfwSetCursorEnterCallback(m_window, s_mouse_enter_callback);
    }
    // if(has_joystick)
    // {
        
    // }
}


void GLFWInput::s_keyboard_callback(GLFWwindow* win, int key, int scancode, int action, int mods)
{  
    if (!win) return;

    auto* input = static_cast<GLFWInput*>(
        glfwGetWindowUserPointer(win)
    );

    if(action == GLFW_PRESS)
        input->m_keyboard.on_key_pressed(input->translate_key(key));
    else if(action == GLFW_RELEASE)
        input->m_keyboard.on_key_released(input->translate_key(key));
    else if(action == GLFW_REPEAT && input->m_keyboard.autorepeat_is_enabled())
        return; // not implemented yet

}

void GLFWInput::s_mouse_move_callback(GLFWwindow* win, double x_pos, double y_pos)
{
    if (!win) return;

    auto* input = static_cast<GLFWInput*>(
        glfwGetWindowUserPointer(win)
    );

    static double lastX = 0.0;
    static double lastY = 0.0;
    static bool firstMouse = true;

    if (firstMouse)
    {
        lastX = x_pos;
        lastY = y_pos;
        firstMouse = false;
        return;
    }

    int dx = static_cast<int>(x_pos - lastX);
    int dy = static_cast<int>(y_pos - lastY);

    lastX = x_pos;
    lastY = y_pos;

    input->m_mouse.on_raw_delta(dx, dy);

}

void GLFWInput::s_mouse_buttons_callback(GLFWwindow* win, int button, int action, int mods)
{
    if (!win) return;

    auto* input = static_cast<GLFWInput*>(
        glfwGetWindowUserPointer(win)
    );
    
    auto [x, y] = input->m_mouse.get_pos();

    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
            input->m_mouse.on_left_press(x, y);
        else if (action == GLFW_RELEASE)
            input->m_mouse.on_left_release(x, y);
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        if (action == GLFW_PRESS)
            input->m_mouse.on_right_press(x, y);
        else if (action == GLFW_RELEASE)
            input->m_mouse.on_right_release(x, y);
    }
    else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
    {
    }

}

void GLFWInput::s_mouse_wheel_callback(GLFWwindow* win, double x_offset, double y_offset)
{
    if (!win) return;

    auto* input = static_cast<GLFWInput*>(
        glfwGetWindowUserPointer(win)
    );

    auto [x, y] = input->m_mouse.get_pos();
    //input->m_mouse.on_wheel_delta(x, y, static_cast<int>(y_offset * 120)); // this has to go
    // not sure whats wrong here
}

void GLFWInput::s_mouse_enter_callback(GLFWwindow* win, int entered)
{
    if (!win) return;

    auto* input = static_cast<GLFWInput*>(
        glfwGetWindowUserPointer(win)
    );

    if(entered) input->m_mouse.on_mouse_enter();
    else input->m_mouse.on_mouse_leave();

}



Key GLFWInput::translate_key(int key)
{
    switch (key)
    {
        // Alphabetic keys
        case GLFW_KEY_A: return Key::A;
        case GLFW_KEY_B: return Key::B;
        case GLFW_KEY_C: return Key::C;
        case GLFW_KEY_D: return Key::D;
        case GLFW_KEY_E: return Key::E;
        case GLFW_KEY_F: return Key::F;
        case GLFW_KEY_G: return Key::G;
        case GLFW_KEY_H: return Key::H;
        case GLFW_KEY_I: return Key::I;
        case GLFW_KEY_J: return Key::J;
        case GLFW_KEY_K: return Key::K;
        case GLFW_KEY_L: return Key::L;
        case GLFW_KEY_M: return Key::M;
        case GLFW_KEY_N: return Key::N;
        case GLFW_KEY_O: return Key::O;
        case GLFW_KEY_P: return Key::P;
        case GLFW_KEY_Q: return Key::Q;
        case GLFW_KEY_R: return Key::R;
        case GLFW_KEY_S: return Key::S;
        case GLFW_KEY_T: return Key::T;
        case GLFW_KEY_U: return Key::U;
        case GLFW_KEY_V: return Key::V;
        case GLFW_KEY_W: return Key::W;
        case GLFW_KEY_X: return Key::X;
        case GLFW_KEY_Y: return Key::Y;
        case GLFW_KEY_Z: return Key::Z;

        // Number keys (top row)
        // case GLFW_KEY_0: return Key::Num0;
        // case GLFW_KEY_1: return Key::Num1;
        // case GLFW_KEY_2: return Key::Num2;
        // case GLFW_KEY_3: return Key::Num3;
        // case GLFW_KEY_4: return Key::Num4;
        // case GLFW_KEY_5: return Key::Num5;
        // case GLFW_KEY_6: return Key::Num6;
        // case GLFW_KEY_7: return Key::Num7;
        // case GLFW_KEY_8: return Key::Num8;
        // case GLFW_KEY_9: return Key::Num9;

        
        // Others
        case GLFW_KEY_SPACE: return Key::Space;
        case GLFW_KEY_ESCAPE: return Key::Escape;

        default: return Key::Unknown;
    }
}