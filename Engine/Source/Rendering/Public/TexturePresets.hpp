#pragma once
#include <algorithm>
#include <bit>

#include "RHI/Public/RHIDefinitions.hpp"

namespace texture_presets
{
    constexpr uint32_t full_mip_count(uint32_t width, uint32_t height)
    {
        return static_cast<uint32_t>(std::bit_width(std::max(width, height)));
    }

    constexpr TextureDesc sampled_2d(uint32_t width, uint32_t height, Format format)
    {
        TextureDesc desc{};
        desc.width      = width;
        desc.height     = height;
        desc.mip_levels = full_mip_count(width, height);
        desc.format     = format;
        desc.usage      = TextureUsage::Sampled | 
                          TextureUsage::CopyDst | 
                          TextureUsage::CopySrc;
        return desc;
    }

    constexpr TextureDesc attachment_2d(uint32_t width, uint32_t height, Format format, TextureUsage usage)
    {
        TextureDesc desc{};
        desc.width  = width;
        desc.height = height;
        desc.format = format;
        desc.usage  = usage;
        return desc;
    }

    constexpr TextureDesc albedo(uint32_t w, uint32_t h)     
    { return sampled_2d(w, h, Format::R8G8B8A8_SRGB); }

    constexpr TextureDesc emissive(uint32_t w, uint32_t h)   
    { return sampled_2d(w, h, Format::R8G8B8A8_SRGB); }

    constexpr TextureDesc normal_map(uint32_t w, uint32_t h) 
    { return sampled_2d(w, h, Format::R8G8B8A8_UNORM); }

    constexpr TextureDesc metallic(uint32_t w, uint32_t h)   
    { return sampled_2d(w, h, Format::R8_UNORM); }

    constexpr TextureDesc roughness(uint32_t w, uint32_t h)  
    { return sampled_2d(w, h, Format::R8_UNORM); }

    constexpr TextureDesc ao(uint32_t w, uint32_t h)         
    { return sampled_2d(w, h, Format::R8_UNORM); }

    constexpr TextureDesc height_map(uint32_t w, uint32_t h) 
    { return sampled_2d(w, h, Format::R16_UNORM); }


    // packed: R = occlusion, G = roughness, B = metallic (glTF channel layout)
    constexpr TextureDesc orm(uint32_t w, uint32_t h)        
    { return sampled_2d(w, h, Format::R8G8B8A8_UNORM); } 

    constexpr TextureDesc cubemap(uint32_t size, Format format = Format::R16G16B16A16_SFLOAT)
    {
        TextureDesc desc   = sampled_2d(size, size, format);
        desc.dimension     = TextureDimension::Cube;
        desc.array_layers  = 6;
        desc.usage         = desc.usage | TextureUsage::Storage; 
        return desc;
    }

    constexpr TextureDesc brdf_lut(uint32_t size = 512)
    {
        return attachment_2d
        (
            size, size, 
            Format::R16G16_SFLOAT,
            TextureUsage::Sampled | TextureUsage::Storage
        );
    }


    constexpr TextureDesc color_target(uint32_t w, uint32_t h, Format format = Format::R8G8B8A8_UNORM)
    {
        TextureDesc desc = attachment_2d
        (
            w, h,
            format,
            TextureUsage::ColorTarget | TextureUsage::Sampled
        );
        desc.memory_desc.dedicated = true; // large, recreated on resize
        return desc;
    }

    constexpr TextureDesc hdr_target(uint32_t w, uint32_t h)
    {
        return color_target(w, h, Format::R16G16B16A16_SFLOAT);
    }

    constexpr TextureDesc depth_buffer(uint32_t w, uint32_t h)
    {
        TextureDesc desc = attachment_2d
        (
            w, h,
            Format::D32_SFLOAT_S8_UINT,
            TextureUsage::DepthStencil | TextureUsage::Sampled
        );
        desc.memory_desc.dedicated = true;
        return desc;
    }

    // depth that is never sampled or stored after the pass
    constexpr TextureDesc transient_depth(uint32_t w, uint32_t h)
    {
        TextureDesc desc = attachment_2d
        (
            w, h,
            Format::D32_SFLOAT_S8_UINT,
            TextureUsage::DepthStencil
        );
        desc.memory_desc.access = MemoryAccess::Transient;
        return desc;
    }

}