#include "VulkanImageView.hpp"
#include "VulkanUtils.hpp"

VulkanImageView::VulkanImageView(VkDevice dev, VulkanTexture& img, TextureViewDesc& desc)
: RHITextureView(img, desc), m_device(dev)
{
    const Format format = desc.format == Format::UNDEFINED
        ? img.get_desc().format
        : desc.format;

    VkImageViewCreateInfo info{};
    info.sType    = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    info.image    = img.get_handle(); 
    info.viewType = desc.layerCount > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY
                                        : VK_IMAGE_VIEW_TYPE_2D;
    info.format   = to_vk_format(format); 

    info.subresourceRange.aspectMask     = aspect_from_format(info.format);
    info.subresourceRange.baseMipLevel   = desc.baseMip;
    info.subresourceRange.levelCount     = desc.mipCount;
    info.subresourceRange.baseArrayLayer = desc.baseLayer;
    info.subresourceRange.layerCount     = desc.layerCount;


    m_format            = info.format;
    m_subresource_range = info.subresourceRange;

    VK_ASSERT_MSG
    (
        vkCreateImageView
        (
            m_device, 
            &info, 
            nullptr, 
            &m_handle
        ),
        "Failed to create vulkan image view !"
    );


}

VulkanImageView::~VulkanImageView()
{
    if (m_handle != VK_NULL_HANDLE)
        vkDestroyImageView(m_device, m_handle, nullptr);
}


VkImageView VulkanImageView::get_handle() const
{
    return m_handle;
}

VkFormat VulkanImageView::get_format() const
{
    return m_format;
}

VkImageSubresourceRange VulkanImageView::get_subresource_range() const
{
    return m_subresource_range;
}
    
VulkanTexture & VulkanImageView::get_image()
{
    return static_cast<VulkanTexture&>(get_texture());
}

const VulkanTexture & VulkanImageView::get_image() const
{
    return static_cast<const VulkanTexture&>(get_texture());
}