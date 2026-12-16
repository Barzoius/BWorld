#pragma once

#include "../Public/Window.hpp"
#include <GLFW/glfw3.h>





class GLFWWindow : public Window
{
private:
    GLFWwindow* m_window  = nullptr;
public:
    GLFWWindow(uint32_t width, uint32_t height, const char* title);
    ~GLFWWindow() override;

    void poll_events()          override;
    bool should_close()   const override;
    void close()          const override;   

    uint32_t get_width()  const override;
    uint32_t get_height() const override;

    uint32_t get_framebuffer_width() const override;
    uint32_t get_framebuffer_height() const override;

    NativeWindowHandle get_native_handle() const override;

    std::vector<const char*> get_vulkan_extensions() const override;

    bool update_resolution() override;

    GLFWwindow * get_glfw_window() const noexcept;
private:
    static void s_framebuffer_resize_callback(GLFWwindow*, int, int);
};