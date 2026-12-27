#pragma once

#include <vulkan/vulkan.h>
#include <mutex>
#include <span>

class VulkanQueue
{
public:
    VulkanQueue(VkDevice device, uint32_t index) :  m_family(index)
    {
        vkGetDeviceQueue(device, index, 0, &m_handle);        
    }

    ~VulkanQueue()
    {
    }

    VulkanQueue(const VulkanQueue&)            = delete;
    VulkanQueue& operator=(const VulkanQueue&) = delete;

    VkResult submit(std::span<const VkSubmitInfo2> submits, VkFence fence = VK_NULL_HANDLE)
    {
        std::scoped_lock lock(m_mutex);

        return vkQueueSubmit2
        (
            m_handle, 
            static_cast<uint32_t>(submits.size()), 
            submits.data(), 
            fence
        );
    }

    VkResult submit(const VkSubmitInfo2 submit, VkFence fence = VK_NULL_HANDLE)
    {
        std::scoped_lock lock(m_mutex);

        return vkQueueSubmit2
        (
            m_handle, 
            1, 
            &submit, 
            fence
        );
    }

    VkResult wait()
    {
        std::scoped_lock lock(m_mutex);
        return vkQueueWaitIdle(m_handle);
    }

    VkQueue  get_handle()  const { return m_handle; }
    uint32_t get_family() const { return m_family; }

private:
    VkQueue    m_handle = VK_NULL_HANDLE;
    uint32_t   m_family = 0;
    std::mutex m_mutex;
};