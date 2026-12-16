#pragma once

#include "RHIDefinitions.hpp"

#include <vector>
#include <vulkan/vulkan.h>


struct SwapchainDetails
{
    VkSurfaceCapabilitiesKHR        capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR>   present_modes;
};


inline VkDeviceSize aligned_size(VkDeviceSize value, VkDeviceSize alignment)
{
    return (value + alignment - 1) & ~(alignment - 1);
}


constexpr VkFormat to_vk_format(Format format)
{
    switch (format)
    {
        case Format::UNDEFINED:              return VK_FORMAT_UNDEFINED;

        case Format::R8_UNORM:               return VK_FORMAT_R8_UNORM;
        case Format::R8G8_UNORM:             return VK_FORMAT_R8G8_UNORM;
        case Format::R8G8B8A8_UNORM:         return VK_FORMAT_R8G8B8A8_UNORM;
        case Format::R8G8B8A8_SRGB:          return VK_FORMAT_R8G8B8A8_SRGB;

        case Format::R16_UNORM:              return VK_FORMAT_R16_UNORM;
        case Format::R16_SFLOAT:             return VK_FORMAT_R16_SFLOAT;
        case Format::R16G16_UNORM:           return VK_FORMAT_R16G16_UNORM;
        case Format::R16G16_SFLOAT:          return VK_FORMAT_R16G16_SFLOAT;
        case Format::R16G16_SINT:            return VK_FORMAT_R16G16_SINT;
        case Format::R16G16B16A16_UNORM:     return VK_FORMAT_R16G16B16A16_UNORM;
        case Format::R16G16B16A16_SFLOAT:    return VK_FORMAT_R16G16B16A16_SFLOAT;

        case Format::R32_UINT:               return VK_FORMAT_R32_UINT;
        case Format::R32_SFLOAT:             return VK_FORMAT_R32_SFLOAT;
        case Format::R32G32_SFLOAT:          return VK_FORMAT_R32G32_SFLOAT;
        case Format::R32G32B32_SFLOAT:       return VK_FORMAT_R32G32B32_SFLOAT;
        case Format::R32G32B32A32_SFLOAT:    return VK_FORMAT_R32G32B32A32_SFLOAT;

        case Format::D32_SFLOAT_S8_UINT:     return VK_FORMAT_D32_SFLOAT_S8_UINT;

        default:                            return VK_FORMAT_UNDEFINED;
    }
}


constexpr VkColorSpaceKHR to_vk_mode(ColorMode mode)
{
    switch (mode)
    {
        case ColorMode::UNDEFINED: return VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        case ColorMode::SRGB:      return VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        case ColorMode::UNORM:     return VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        case ColorMode::HDR10:     return VK_COLOR_SPACE_HDR10_ST2084_EXT;;

        default:                   return VK_COLOR_SPACE_SRGB_NONLINEAR_KHR ;
    }
}