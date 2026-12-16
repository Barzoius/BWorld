#pragma once

#include "../../Platform/Public/NativeWindowHandle.hpp"

#include <vector>
#include <cstdint>

struct RHIInitInfo
{
    explicit RHIInitInfo(Window& window)
        : window(window)
    {
    }

    Window& window;
};

struct VulkanRHIInitInfo : RHIInitInfo
{
    explicit VulkanRHIInitInfo(Window& window)
        : RHIInitInfo(window)
    {
    }

    std::vector<const char*> extensions;
};