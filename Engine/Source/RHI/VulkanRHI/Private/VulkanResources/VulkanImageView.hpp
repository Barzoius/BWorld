#pragma once

#include "VulkanImage.hpp"

class VulkanImageView
{
public:
    VulkanImageView(VulkanImage &img, VkImageViewType type, VkFormat format = VK_FORMAT_UNDEFINED,
              uint32_t mip_level = 0,    uint32_t array_layer = 0, 
              uint32_t n_mip_levels = 0, uint32_t n_array_layers = 0);

    VulkanImageView(VulkanImageView &) = delete;
    VulkanImageView(VulkanImageView &&other);
    ~VulkanImageView();

    VulkanImageView & operator = (const VulkanImageView &) = delete;
    VulkanImageView & operator = (VulkanImageView &&)      = delete;

    void set_image(VulkanImage &image);
    
    VkFormat                 get_format()             const;
    VkImageSubresourceRange  get_subresource_range()  const;
    VkImageSubresourceLayers get_subresource_layers() const;
    const VulkanImage &      get_image()              const;
private:
    VkImageView             m_handle = VK_NULL_HANDLE;
    VulkanImage*            m_image{};
    VkFormat                m_format;
    VkImageSubresourceRange m_subresource_range;
};