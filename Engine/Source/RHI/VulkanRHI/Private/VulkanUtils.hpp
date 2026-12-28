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

inline SwapchainDetails query_swapchain_details(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    SwapchainDetails details;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);

    if (formatCount != 0)
    {
        details.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
    }

    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);

    if (presentModeCount != 0)
    {
        details.present_modes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.present_modes.data());
    }

    return details;
}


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

constexpr VkAttachmentLoadOp to_vk_load_op(RHILoadOperation op)
{
    switch (op)
    {
        case RHILoadOperation::Load:
            return VK_ATTACHMENT_LOAD_OP_LOAD;

        case RHILoadOperation::Clear:
            return VK_ATTACHMENT_LOAD_OP_CLEAR;

        case RHILoadOperation::DontCare:
            return VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    }
}

constexpr VkAttachmentStoreOp to_vk_store_op(RHIStoreOperation op)
{
    switch (op)
    {
        case RHIStoreOperation::Store:
            return VK_ATTACHMENT_STORE_OP_STORE;

        case RHIStoreOperation::DontCare:
            return VK_ATTACHMENT_STORE_OP_DONT_CARE;
    }
}

constexpr VkImageType to_vk_image_type(TextureDimension dim)
{
    switch (dim)
    {
        case TextureDimension::Tex1D:
        case TextureDimension::Tex1DArray: return VK_IMAGE_TYPE_1D;
        case TextureDimension::Tex3D:      return VK_IMAGE_TYPE_3D;
        default:                           return VK_IMAGE_TYPE_2D; // 2D, arrays, cubes
    }
}


constexpr bool has(TextureUsage value, TextureUsage bit)
{
    return (static_cast<uint32_t>(value) & static_cast<uint32_t>(bit)) != 0;
}

constexpr VkImageUsageFlags to_vk_image_usage(TextureUsage usage)
{
    VkImageUsageFlags out = 0;
    if (has(usage, TextureUsage::Sampled))      out |= VK_IMAGE_USAGE_SAMPLED_BIT;
    if (has(usage, TextureUsage::Storage))      out |= VK_IMAGE_USAGE_STORAGE_BIT;
    if (has(usage, TextureUsage::ColorTarget))  out |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (has(usage, TextureUsage::DepthStencil)) out |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    if (has(usage, TextureUsage::CopySrc))      out |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (has(usage, TextureUsage::CopyDst))      out |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (has(usage, TextureUsage::Transient))    out |= VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT;
    // Present: swapchain images come from the swapchain, not vkCreateImage
    return out;
}


constexpr VkImageAspectFlags aspect_from_format(VkFormat format)
{
    switch (format)
    {
    case VK_FORMAT_D16_UNORM:
    case VK_FORMAT_X8_D24_UNORM_PACK32:
    case VK_FORMAT_D32_SFLOAT:
        return VK_IMAGE_ASPECT_DEPTH_BIT;
    case VK_FORMAT_S8_UINT:
        return VK_IMAGE_ASPECT_STENCIL_BIT;
    case VK_FORMAT_D16_UNORM_S8_UINT:
    case VK_FORMAT_D24_UNORM_S8_UINT:
    case VK_FORMAT_D32_SFLOAT_S8_UINT:
        return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    default:
        return VK_IMAGE_ASPECT_COLOR_BIT;
    }
}

