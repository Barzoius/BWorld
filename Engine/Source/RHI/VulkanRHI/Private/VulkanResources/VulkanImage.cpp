#include "VulkanImage.hpp"
#include "VulkanDevice.hpp"

VulkanTexture::VulkanTexture(VulkanDevice& dev, TextureDesc& desc) 
: RHITexture(desc), m_device(dev)
{
    const bool is_cube = desc.dimension == TextureDimension::Cube ||
                         desc.dimension == TextureDimension::CubeArray;
    const bool is_3d   = desc.dimension == TextureDimension::Tex3D;

    if (is_cube)
    {
        assert(desc.width == desc.height && desc.sample_count == 1);
        assert(desc.array_layers % 6 == 0);
        assert(desc.dimension != TextureDimension::Cube || desc.array_layers == 6);
    }

    if (is_3d) assert(desc.array_layers == 1);

    m_create_info.imageType     = to_vk_image_type(desc.dimension);
    m_create_info.format        = to_vk_format(desc.format);
    m_create_info.extent        = { desc.width, desc.height, desc.depth };
    m_create_info.mipLevels     = desc.mip_levels;
    m_create_info.arrayLayers   = desc.array_layers;

    m_create_info.samples       = static_cast<VkSampleCountFlagBits>(desc.sample_count);
    m_create_info.tiling        = VK_IMAGE_TILING_OPTIMAL;
    m_create_info.usage         = to_vk_image_usage(desc.usage);
    m_create_info.sharingMode   = VK_SHARING_MODE_EXCLUSIVE;
    m_create_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    if (is_cube)
        m_create_info.flags |= VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
    if (is_3d && has(desc.usage, TextureUsage::ColorTarget))
        m_create_info.flags |= VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT;

    // format list is core in Vulkan 1.2  
    std::array<VkFormat, 5> formats{ m_create_info.format };
    uint32_t format_count = 1;
    for (Format f : desc.view_formats)
        if (f != Format::UNDEFINED && f != desc.format)
            formats[format_count++] = to_vk_format(f);

    VkImageFormatListCreateInfo format_list
    { VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO };
    if (format_count > 1)
    {
        format_list.viewFormatCount = format_count;
        format_list.pViewFormats    = formats.data();
        m_create_info.flags        |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;
        m_create_info.pNext         = &format_list;
    }
    
    m_allocation = std::make_unique<Allocated<VkImage>>();
    m_allocation -> set_alloc_info(desc.memory_desc);

    VK_ASSERT_MSG
    (
        m_allocation->create(m_handle, m_create_info), 
        "image creation failed"
    );

    m_create_info.pNext = nullptr;
}

VulkanTexture::~VulkanTexture()
{
    m_allocation->destroy(m_handle);
}