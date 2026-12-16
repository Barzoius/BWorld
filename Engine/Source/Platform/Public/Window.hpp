#pragma once

#include <cstdint>

#include "NativeWindowHandle.hpp"
#include "Input/Input.hpp"

class Window
{
public:
    virtual ~Window() = default;

    virtual void                     poll_events()                  = 0;
    virtual bool                     should_close()           const = 0;
    virtual void                     close()                  const = 0;  
    virtual uint32_t                 get_width()              const = 0;
    virtual uint32_t                 get_height()             const = 0;
    virtual uint32_t                 get_framebuffer_width()  const = 0;
    virtual uint32_t                 get_framebuffer_height() const = 0;

    virtual NativeWindowHandle       get_native_handle()      const = 0;
    virtual std::vector<const char*> get_vulkan_extensions()  const = 0;

    virtual bool                     update_resolution()            = 0;
protected:
    bool m_resized = false;
};