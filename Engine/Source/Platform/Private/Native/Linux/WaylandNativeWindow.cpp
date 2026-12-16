#define GLFW_EXPOSE_NATIVE_WAYLAND

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "NativeWindow.hpp"


NativeWindowHandle GetNativeWindowHandle(GLFWwindow* window)
{
    NativeWindowHandle handle{};

    handle.system = WindowSystem::Wayland;
    
    handle.wayland.display = glfwGetWaylandDisplay();
    handle.wayland.surface = glfwGetWaylandWindow(window);

    return handle;
}