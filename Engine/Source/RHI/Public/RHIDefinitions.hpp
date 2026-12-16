#pragma once

#include <cstdint>

// enum class RHIInterfaceType
// {
//     Null,
//     D3D12,
//     Vulkan,
//     OpenGL,
// };

enum class ColorMode
{
    UNDEFINED = 0,
    
    SRGB,        
    UNORM,      
    HDR10,    
    
    COUNT,
};

enum class Format
{
    UNDEFINED = 0,

    // 8
    R8_UNORM,
	R8G8_UNORM,
	R8G8B8A8_UNORM,
	R8G8B8A8_SRGB,

	// 16 
	R16_UNORM,
	R16_SFLOAT,
	R16G16_UNORM,
	R16G16_SFLOAT,
	R16G16_SINT,
	R16G16B16A16_UNORM,
	R16G16B16A16_SFLOAT,

	// 32 
	R32_UINT,
	R32_SFLOAT,
	R32G32_SFLOAT,
	R32G32B32_SFLOAT,
	R32G32B32A32_SFLOAT,

	D32_SFLOAT_S8_UINT,

    COUNT,

};

struct SwapchainDescriptor
{
	uint32_t  width;
	uint32_t  height;
	Format    format;
    ColorMode mode;
};
