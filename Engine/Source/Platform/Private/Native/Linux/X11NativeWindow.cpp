#define GLFW_EXPOSE_NATIVE_X11

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "NativeWindow.hpp"

NativeWindowHandle GetNativeWindowHandle(GLFWwindow* window)
{
    NativeWindowHandle handle{};

    handle.system = WindowSystem::X11;
    
    handle.x11.display = glfwGetX11Display();
    handle.x11.window = glfwGetX11Window(window);
    
    return handle;
}