#include "RHIInit.hpp"
#include "IDynamicRHIModule.hpp"
#include "VulkanRHIModule.hpp"
// #include "OpenglRHIModule.hpp"

// DynamicRHI *gDynamicRHI = nullptr;

#include <iostream>


std::unique_ptr<DynamicRHI> initialize_RHI(RHIInterfaceType api, Window& wnd)
{
    std::unique_ptr<IDynamicRHIModule> module;

    switch (api)
    {
        case RHIInterfaceType::Vulkan:
            module = std::make_unique<VulkanRHIModule>();
            break;

        // case RHIInterfaceType::OpenGL:
        //     module = std::make_unique<OpenglRHIModule>();
        //     break;
        case RHIInterfaceType::D3D12:
            break;
        case RHIInterfaceType::Null:
            break;

        default:
            break;
    }

    if (!module || !module->is_supported())
        throw std::runtime_error("RHI not supported");

    if (api == RHIInterfaceType::Vulkan)
    {
        VulkanRHIInitInfo info(wnd);

        info.extensions = wnd.get_vulkan_extensions();

        return module->create_RHI(info);
    }
    else
    {
        RHIInitInfo info(wnd);

        info.window = wnd;

        return module->create_RHI(info);
    }
}