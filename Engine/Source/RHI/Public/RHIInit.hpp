#pragma once 

#include <memory>


#include "../../Platform/Public/Window.hpp"



class DynamicRHI;


enum class RHIInterfaceType
{
    Null,
    D3D12,
    Vulkan,
    OpenGL,
};


std::unique_ptr<DynamicRHI> initialize_RHI(RHIInterfaceType, Window&);
