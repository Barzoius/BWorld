#pragma once 

#include "RHITexture.hpp"
#include "VulkanAllocation.hpp"

#include <unordered_set>

class VulkanDevice;
class VulkanTextureView;

class VulkanTexture : public RHITexture
{
public:
    VulkanTexture(VulkanDevice&, TextureDesc&);

    VulkanTexture(const VulkanTexture &) = delete;
    //VulkanTexture(VulkanTexture &&other) noexcept;
    ~VulkanTexture() override;

    VulkanTexture &operator = (const VulkanTexture &) = delete;
	VulkanTexture &operator = (VulkanTexture &&)      = delete;

    std::unordered_set<VulkanTextureView*> & get_views();
    VkImage get_handle() const { return m_handle; }
private:
    VkImageCreateInfo & get_create_info();
private:
    VkImage       m_handle;
    VulkanDevice& m_device;
    VkImageCreateInfo m_create_info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};

    VmaAllocationCreateInfo m_alloc_create_info = {};

    VkImageSubresource              m_subresource{};

    std::unordered_set<VulkanTextureView*>  m_views;
    std::unique_ptr<Allocated<VkImage>>   m_allocation;
};


class VulkanImage
{

};