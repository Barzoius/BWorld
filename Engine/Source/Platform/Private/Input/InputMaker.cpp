#include "Input/InputMaker.hpp"
#include "Input/Input.hpp"

#include "GLFWInput.hpp"


#include "../GLFWWindow.hpp"
// #include "../SDLWindow.hpp"


std::unique_ptr<Input> create_input(
    InputAPI api,
    Window&  win,
    bool     kbd,
    bool     mouse,
    bool     jstick)
{
    switch (api)
    {
        case InputAPI::GLFW:
        {
            auto& glfwWindow = static_cast<GLFWWindow&>(win);
            return std::make_unique<GLFWInput>(glfwWindow.get_glfw_window(),
                   kbd, mouse, jstick);
        }
        // case InputAPI::SDL:
        //     return std::make_unique<SDLInput>(
                
        //     );
    }

    return nullptr;

}