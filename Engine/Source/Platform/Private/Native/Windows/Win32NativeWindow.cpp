#define GLFW_EXPOSE_NATIVE_WIN32

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "../NativeWindow.hpp"

NativeWindowHandle GetNativeWindowHandle(GLFWwindow* window)
{
    NativeWindowHandle handle{};

    handle.system = WindowSystem::Win32;
    handle.win32.hwnd = glfwGetWin32Window(window);

    return handle;
}