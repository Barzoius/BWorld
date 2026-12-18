#pragma once

#include "VMA/vk_mem_alloc.hpp"

class VulkanDevice;
class VulkanInstance;

class VulkanAllocator
{
public:
    VulkanAllocator() = default;
    ~VulkanAllocator();

    VulkanAllocator(const VulkanAllocator&)            = delete;
    VulkanAllocator& operator=(const VulkanAllocator&) = delete;

    void initialize(VulkanDevice&, VulkanInstance&);
    void destroy();

    VmaAllocator get_handle() const
    {
        return m_allocator;
    }

private:
    VmaAllocator m_allocator = VK_NULL_HANDLE;
};