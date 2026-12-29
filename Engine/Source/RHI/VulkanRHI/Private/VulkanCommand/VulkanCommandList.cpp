#include "VulkanCommandList.hpp"
#include "VulkanUtils.hpp"
#include "VulkanChecks.hpp"

#include <vector>

VulkanCommandList::VulkanCommandList(VkCommandBuffer buffer) 
: m_buffer(buffer)
{
    if (m_buffer == VK_NULL_HANDLE)
        VK_NO_RESULT_MSG("Invalid Vulkan command buffer!");
}

void VulkanCommandList::begin()
{
    VkCommandBufferBeginInfo info{};
    
    info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    VK_ASSERT_MSG
    ( 
        vkBeginCommandBuffer(m_buffer, &info),
        "Failed to begin command buffer!"
    );

}

void VulkanCommandList::end()
{
    VK_ASSERT_MSG
    ( 
        vkEndCommandBuffer(m_buffer),
        "Failed to end command buffer!"
    );
}

void VulkanCommandList::begin_rendering(const RHIRenderingInfo& info)
{
    // if(info.width == 0 || info.height == 0)
    //     VK_NO_RESULT_MSG("Invalid rendering extent!");

    std::vector<VkRenderingAttachmentInfo> colorAttachments;
    colorAttachments.reserve(info.colorAttachments.size());

    
}

void VulkanCommandList::end_rendering()
{
    vkCmdEndRendering(m_buffer);
}

void VulkanCommandList::bind_pipeline()
{

}

void VulkanCommandList::bind_vertex_buffer()
{

}

void VulkanCommandList::draw()
{

}

void VulkanCommandList::draw_indexed()
{
    
}

void VulkanCommandList::set_states()
{
    
}