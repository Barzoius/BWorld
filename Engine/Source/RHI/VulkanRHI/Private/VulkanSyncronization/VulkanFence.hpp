#pragma once

#include <vulkan/vulkan.h>

class VulkanFence
{
public:
    VulkanFence(VkDevice, bool signaled = false);
    ~VulkanFence();
    void wait();
    void reset();

    VkFence get_hande() const { return m_handle; }
private:
    VkDevice m_device;
    VkFence  m_handle = VK_NULL_HANDLE;
};