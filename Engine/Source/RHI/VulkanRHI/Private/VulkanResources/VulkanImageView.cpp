#include "VulkanImageView.hpp"
#include "VulkanImage.hpp"
#include "VulkanUtils.hpp"


VulkanTextureView::VulkanTextureView(VkDevice dev, TextureViewDesc& desc)
: RHITextureView(desc), m_device(dev)
{
    assert(desc.texture);
    auto* img = static_cast<VulkanTexture*>(desc.texture);


    const Format format = desc.format == Format::UNDEFINED
        ? img->get_desc().format
        : desc.format;

    VkImageViewCreateInfo info{};
    info.sType    = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    info.image    = img->get_handle(); 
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

VulkanTextureView::~VulkanTextureView()
{
    if (m_handle != VK_NULL_HANDLE)
        vkDestroyImageView(m_device, m_handle, nullptr);
}


VkImageView VulkanTextureView::get_handle() const
{
    return m_handle;
}

VkFormat VulkanTextureView::get_format() const
{
    return m_format;
}

VkImageSubresourceRange VulkanTextureView::get_subresource_range() const
{
    return m_subresource_range;
}
    
VulkanTexture & VulkanTextureView::get_image()
{
    return static_cast<VulkanTexture&>(get_texture());
}

const VulkanTexture & VulkanTextureView::get_image() const
{
    return static_cast<const VulkanTexture&>(get_texture());
}