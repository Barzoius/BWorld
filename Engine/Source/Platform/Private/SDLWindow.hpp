#pragma once

#include "../Public/Window.hpp"

struct SDLwindow{};

class SDLWindow : public Window
{
private:
    SDLwindow* m_window = nullptr;
public:
    SDLWindow(uint32_t width, uint32_t height, const char* title);
    ~SDLWindow() override;

    void poll_events()          override;
    bool should_close()   const override;
    void close()          const override;   

    uint32_t get_width()  const override;
    uint32_t get_height() const override;

    uint32_t get_framebuffer_width() const override;
    uint32_t get_framebuffer_height() const override;
    
    bool update_resolution() override;

    NativeWindowHandle get_native_handle() const override;

    std::vector<const char*> get_vulkan_extensions() const override;
};