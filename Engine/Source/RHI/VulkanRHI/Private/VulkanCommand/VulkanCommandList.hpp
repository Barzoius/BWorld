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

    void set_states()                      override;

public:
    void set_vertex_input();

    void set_viewport();
    void set_scissor();

    void set_cull_mode();
    void set_front_face();

    void set_depth_test();
    void set_depth_write();
    void set_depth_compare_op();
    void set_depth_bias();

    void set_stencil_test();

    void set_primitive_topology();
    void set_polygon_mode();
    void set_primitive_restart();

    void set_rasterizer_discard();
    void set_rasterizer_samples();

    void set_alpha_to_coverage();

    void set_sample_mask();

    void set_color_blend();
    void set_color_write_mask();

    void bind_descriptor_heap();
private:
    VkCommandBuffer m_buffer  = VK_NULL_HANDLE;
};