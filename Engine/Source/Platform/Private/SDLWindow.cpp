

#include "SDLWindow.hpp"
#include "Native/NativeWindow.hpp"

SDLWindow::SDLWindow(uint32_t width, uint32_t height, const char* title)
{

}

SDLWindow::~SDLWindow()
{
    
}


void SDLWindow::poll_events()
{
   
}

bool SDLWindow::should_close() const
{
    return false;
}

void SDLWindow::close() const
{

}

uint32_t SDLWindow::get_width() const
{
    return 0u;
}

uint32_t SDLWindow::get_height() const
{
    return 0u;
}

uint32_t SDLWindow::get_framebuffer_width() const
{
    return 0u;
}

uint32_t SDLWindow::get_framebuffer_height() const
{
    return 0u;
}
    
bool SDLWindow::update_resolution() 
{
    return false;
}

NativeWindowHandle SDLWindow::get_native_handle() const
{
    return {};
}

std::vector<const char*> SDLWindow::get_vulkan_extensions() const
{
    return {};
}