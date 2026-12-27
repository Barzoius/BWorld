#include "VulkanSemaphore.hpp"
#include "VulkanChecks.hpp"
#include "VulkanConstants.hpp"


VulkanSemaphore::VulkanSemaphore(VkDevice device, VkSemaphoreType type, uint64_t initial_value) : m_device(device)
{
    VkSemaphoreTypeCreateInfo smph_type_info
    {
        .sType         = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
        .semaphoreType = type,
        .initialValue  = initial_value
    };

    VkSemaphoreCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    create_info.pNext = &smph_type_info;
  
    VK_ASSERT_MSG
    (
        vkCreateSemaphore
        (
            m_device,
            &create_info, 
            nullptr, 
            &m_handle
        ), 
        "Failed to create semaphore!"
    );
}

VulkanSemaphore::~VulkanSemaphore() = default;

void VulkanSemaphore::destroy()
{
    if (m_handle != VK_NULL_HANDLE)
    {
        vkDestroySemaphore
        (
            m_device,
            m_handle,
            nullptr
        );
    }
}

void VulkanSemaphore::wait(uint64_t value)
{
    VkSemaphoreWaitInfo wait_info
    {
        .sType          = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,
        .semaphoreCount = 1,
        .pSemaphores    = &m_handle,
        .pValues        = &value
    };
    vkWaitSemaphores(m_device, &wait_info, UINT64_MAX);
}
