#pragma once

#include <vulkan/vulkan.h>

class VulkanSemaphore
{
public:
    explicit VulkanSemaphore(VkDevice device);
    ~VulkanSemaphore();

    void destroy();
    void wait(uint64_t);

    VulkanSemaphore(const VulkanSemaphore&)            = delete;
    VulkanSemaphore& operator=(const VulkanSemaphore&) = delete;

    VulkanSemaphore(VulkanSemaphore&& other)            noexcept;
    VulkanSemaphore& operator=(VulkanSemaphore&& other) noexcept;

    VkSemaphore get_handle() const { return m_handle; }

private:
    VkDevice    m_device;
    VkSemaphore  m_handle = VK_NULL_HANDLE;
};