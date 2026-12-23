#pragma once

#include "RHITextureView.hpp"
#include "VulkanImage.hpp"


class VulkanImageView : public RHITextureView
{
public:
    VulkanImageView(VkDevice, VulkanTexture&, TextureViewDesc&);

    VulkanImageView(VulkanImageView &)       = delete;
    VulkanImageView(VulkanImageView &&other) = delete;
    ~VulkanImageView();

    VulkanImageView & operator = (const VulkanImageView &) = delete;
    VulkanImageView & operator = (VulkanImageView &&)      = delete;

    void set_image(VulkanTexture &image);

    VkImageView              get_handle()             const;
    VkFormat                 get_format()             const;
    VkImageSubresourceRange  get_subresource_range()  const;
    VkImageSubresourceLayers get_subresource_layers() const;

    VulkanTexture &      get_image();
    const VulkanTexture& get_image() const;  
private:
    VkDevice                m_device = VK_NULL_HANDLE;
    VkImageView             m_handle = VK_NULL_HANDLE;
    VkFormat                m_format;
    VkImageSubresourceRange m_subresource_range;
};