#include "VulkanFence.hpp"
#include "VulkanChecks.hpp"

VulkanFence::VulkanFence(VkDevice dev, bool signaled ) : m_device(dev)
{
    VkFenceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    info.flags = signaled ? VK_FENCE_CREATE_SIGNALED_BIT : 0;

    VK_ASSERT_MSG
    (
        vkCreateFence
        (
            m_device,
            &info,
            nullptr,
            &m_handle
        ),
        "Failed to create a fence!" 
    );
}

VulkanFence::~VulkanFence()
{
    vkDestroyFence(m_device, m_handle, nullptr);
}


void VulkanFence::wait()
{
    vkWaitForFences
    (
        m_device, 
        1, 
        &m_handle,
        VK_TRUE, 
        UINT64_MAX
    );
}


void VulkanFence::reset()
{
    vkResetFences
    (
        m_device, 
        1, 
        &m_handle
    );
}