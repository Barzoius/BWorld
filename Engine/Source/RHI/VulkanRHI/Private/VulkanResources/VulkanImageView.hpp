#pragma once

#include "RHITextureView.hpp"

#include <vulkan/vulkan.h>

class VulkanTexture;


class VulkanTextureView : public RHITextureView
{
public:
    VulkanTextureView(VkDevice, TextureViewDesc&);

    VulkanTextureView(VulkanTextureView &)       = delete;
    VulkanTextureView(VulkanTextureView &&other) = delete;
    ~VulkanTextureView();

    VulkanTextureView & operator = (const VulkanTextureView &) = delete;
    VulkanTextureView & operator = (VulkanTextureView &&)      = delete;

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