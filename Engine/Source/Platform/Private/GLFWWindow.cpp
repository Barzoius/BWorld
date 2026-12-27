// #ifdef _WIN32
//     #define GLFW_EXPOSE_NATIVE_WIN32
// #elif defined(__linux__)
//     #ifdef USE_X11
//         #define GLFW_EXPOSE_NATIVE_X11
//     #else
//         #define GLFW_EXPOSE_NATIVE_WAYLAND
//     #endif
// #endif

// #include <GLFW/glfw3.h>
// #include <GLFW/glfw3native.h>


#include "GLFWWindow.hpp"
#include "Native/NativeWindow.hpp"


#include <iostream>
#include "../../external/stb/stb_image.hpp"

GLFWWindow::GLFWWindow(uint32_t width, uint32_t height, const char* title)
{
    glfwInit();

    m_window = glfwCreateWindow(
        width,
        height,
        title,
        nullptr,
        nullptr
    );

    int w, h, channels;

    unsigned char* pixels = stbi_load(
        "Engine/Assets/Images/icon2.png",
        &w,
        &h,
        &channels,
        4 // Force RGBA
    );

    if (!pixels)
    {
        std::cout << "Failed to load icon: "
                << stbi_failure_reason() << std::endl;
    }
    else
    {
        GLFWimage icon;
        icon.width = w;
        icon.height = h;
        icon.pixels = pixels;

        glfwSetWindowIcon(m_window, 1, &icon);

        stbi_image_free(pixels);
    }


    glfwSetFramebufferSizeCallback(m_window, s_framebuffer_resize_callback);
}

GLFWWindow::~GLFWWindow()
{
    if (m_window)
        glfwDestroyWindow(m_window);

    glfwTerminate();
}


void GLFWWindow::poll_events()
{
    glfwPollEvents();
}

bool GLFWWindow::should_close() const
{
    return glfwWindowShouldClose(m_window);
}

void GLFWWindow::close() const 
{ 
    glfwSetWindowShouldClose(m_window, true); 
}

uint32_t GLFWWindow::get_width() const
{
    int width;
    glfwGetWindowSize(m_window, &width, nullptr);
    return static_cast<uint32_t>(width);
}

uint32_t GLFWWindow::get_height() const
{
    int height;
    glfwGetWindowSize(m_window, nullptr, &height);
    return static_cast<uint32_t>(height);
}

uint32_t GLFWWindow::get_framebuffer_width() const 
{
    int width = 0;
    glfwGetFramebufferSize(m_window, &width, nullptr);
    return static_cast<uint32_t>(width);
}

uint32_t GLFWWindow::get_framebuffer_height() const
{
    int height = 0;
    glfwGetFramebufferSize(m_window, nullptr, &height);
    return static_cast<uint32_t>(height);
}

NativeWindowHandle GLFWWindow::get_native_handle() const
{
    return GetNativeWindowHandle(m_window);
}


std::vector<const char*> GLFWWindow::get_vulkan_extensions() const 
{
    uint32_t count = 0;

    const char** extensions = 
        glfwGetRequiredInstanceExtensions(&count);

    if (!extensions || count == 0)
        throw std::runtime_error(
            "Failed to get GLFW Vulkan extensions!");

    return { extensions, extensions + count };
}

GLFWwindow * GLFWWindow::get_glfw_window() const noexcept
{
    return m_window;
}


bool GLFWWindow::update_resolution()
{
    bool flag = m_resized;
    m_resized = false;
    return flag;
}

void GLFWWindow::s_framebuffer_resize_callback(GLFWwindow* win, int w, int h)
{    

    
    GLFWWindow* window = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(win));


    if (window) window->m_resized = true;
}