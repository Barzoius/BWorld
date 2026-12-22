#pragma once

#include <vulkan/vulkan.h>

class VulkanCommandPool
{
public:
    VulkanCommandPool(VkDevice, uint32_t);
    ~VulkanCommandPool();

    VkCommandBuffer allocate(VkCommandBufferLevel level = VK_COMMAND_BUFFER_LEVEL_PRIMARY);
    void reset();

private:
    VkDevice        m_device  = VK_NULL_HANDLE;
    VkCommandPool   m_handle  = VK_NULL_HANDLE;
    uint32_t        m_queue_index;
};