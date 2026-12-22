#include "VulkanCommandPool.hpp"
#include "VulkanChecks.hpp"

VulkanCommandPool::VulkanCommandPool(VkDevice device, uint32_t index) : m_device(device)
{
    VkCommandPoolCreateInfo info
    {
        .sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = index
    };

    VK_ASSERT_MSG
    (
        vkCreateCommandPool(m_device, &info, nullptr, &m_handle),
        "Failed to create command pool!"
    );
}

VulkanCommandPool::~VulkanCommandPool()
{
    vkDestroyCommandPool(m_device, m_handle, nullptr); 
}

VkCommandBuffer VulkanCommandPool::allocate(VkCommandBufferLevel level)
{
    VkCommandBufferAllocateInfo info
    {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = m_handle,
        // these have to be selectable
        .level = level,
        .commandBufferCount = 1
    };

    VkCommandBuffer buffer;

    VK_ASSERT_MSG
    (
        vkAllocateCommandBuffers(m_device, &info, &buffer), 
        "Failed to allocate command buffer!"
    );

    return buffer;
}

void VulkanCommandPool::reset()
{
    VK_ASSERT_MSG
    (
        vkResetCommandPool(m_device, m_handle, 0),
        "Failed to reset command pool!"
    );
}
