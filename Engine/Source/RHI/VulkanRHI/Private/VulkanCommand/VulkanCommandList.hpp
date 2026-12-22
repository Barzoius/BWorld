#pragma once

#include "RHICommandList.hpp"

#include <vulkan/vulkan.h>


class VulkanCommandList : public RHICommandList
{
public:
    explicit VulkanCommandList(VkCommandBuffer);

    VkCommandBuffer get_buffer() const { return m_buffer; }

    void begin()                           override;
    void end()                             override;
    void begin_rendering(const RHIRenderingInfo&) override;
    void end_rendering()                   override;
    void bind_pipeline()                   override;
    void bind_vertex_buffer()              override;
    void draw()                            override;
    void draw_indexed()                    override;
private:
    VkCommandBuffer m_buffer  = VK_NULL_HANDLE;
};