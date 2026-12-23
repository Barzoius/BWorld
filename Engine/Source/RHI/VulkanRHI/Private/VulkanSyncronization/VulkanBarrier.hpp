#pragma once

#include <vulkan/vulkan.h>

#include <cassert>
#include <vector>

#include "VulkanChecks.hpp"

struct Usage
{
    VkPipelineStageFlags2 stage  = VK_PIPELINE_STAGE_2_NONE;
    VkAccessFlags2        access = VK_ACCESS_2_NONE;
    VkImageLayout         layout = VK_IMAGE_LAYOUT_UNDEFINED;
};


constexpr Usage operator|(Usage a, Usage b) noexcept
{
    assert(a.layout == b.layout
        || a.layout == VK_IMAGE_LAYOUT_UNDEFINED
        || b.layout == VK_IMAGE_LAYOUT_UNDEFINED);

    return { a.stage | b.stage, a.access | b.access,
                a.layout != VK_IMAGE_LAYOUT_UNDEFINED ? a.layout : b.layout };
}

// Keeps the stages to wait on, but throws away the old image contents.
// Use only as the source of a barrier.
constexpr Usage discard(Usage u) noexcept
{
    return { u.stage, u.access, VK_IMAGE_LAYOUT_UNDEFINED };
}

namespace usage
{
    inline constexpr Usage none{};

    constexpr Usage uniform(VkPipelineStageFlags2 s) noexcept
    {
        return { s, VK_ACCESS_2_UNIFORM_READ_BIT };
    }
    constexpr Usage sampled(VkPipelineStageFlags2 s) noexcept
    {
        return { s, VK_ACCESS_2_SHADER_SAMPLED_READ_BIT, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
    }
    constexpr Usage storage_read(VkPipelineStageFlags2 s) noexcept
    {
        return { s, VK_ACCESS_2_SHADER_STORAGE_READ_BIT, VK_IMAGE_LAYOUT_GENERAL };
    }
    constexpr Usage storage_write(VkPipelineStageFlags2 s) noexcept
    {
        return { s, VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT, VK_IMAGE_LAYOUT_GENERAL };
    }

    inline constexpr Usage vertex_buffer{ VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT,
                                            VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT };
    inline constexpr Usage index_buffer{ VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT,
                                            VK_ACCESS_2_INDEX_READ_BIT };
    inline constexpr Usage indirect_buffer{ VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
                                            VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT };

    inline constexpr Usage transfer_src{ VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                                            VK_ACCESS_2_TRANSFER_READ_BIT,
                                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL };
    inline constexpr Usage transfer_dst{ VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                                            VK_ACCESS_2_TRANSFER_WRITE_BIT,
                                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL };

    // Read is included for blending and LOAD_OP_LOAD.
    inline constexpr Usage color_attachment{
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
        VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    inline constexpr Usage depth_attachment{
        VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
        VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
        VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };

    // Swapchain
    inline constexpr Usage acquired{ VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT };
    inline constexpr Usage present{ VK_PIPELINE_STAGE_2_NONE, VK_ACCESS_2_NONE,
                                    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR };
}

constexpr VkImageSubresourceRange whole_image(VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT) noexcept
{
    return { aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS };
}

// Collects barriers and records them with a single vkCmdPipelineBarrier2.
class Barrier_Batch
{
public:
    Barrier_Batch& memory(Usage src, Usage dst)
    {
        m_memory.push_back({
            .sType         = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
            .srcStageMask  = src.stage,
            .srcAccessMask = src.access,
            .dstStageMask  = dst.stage,
            .dstAccessMask = dst.access });
        return *this;
    }

    Barrier_Batch& buffer(VkBuffer handle, Usage src, Usage dst,
                            VkDeviceSize offset = 0, VkDeviceSize size = VK_WHOLE_SIZE)
    {
        m_buffers.push_back({
            .sType               = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
            .srcStageMask        = src.stage,
            .srcAccessMask       = src.access,
            .dstStageMask        = dst.stage,
            .dstAccessMask       = dst.access,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .buffer              = handle,
            .offset              = offset,
            .size                = size });
        return *this;
    }

    Barrier_Batch& image(VkImage handle, Usage src, Usage dst,
                            VkImageSubresourceRange range = whole_image())
    {
        assert(dst.layout != VK_IMAGE_LAYOUT_UNDEFINED);
        m_images.push_back({
            .sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
            .srcStageMask        = src.stage,
            .srcAccessMask       = src.access,
            .dstStageMask        = dst.stage,
            .dstAccessMask       = dst.access,
            .oldLayout           = src.layout,
            .newLayout           = dst.layout,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image               = handle,
            .subresourceRange    = range });
        return *this;
    }

    void flush(VkCommandBuffer cmd)
    {
        if (m_memory.empty() && m_buffers.empty() && m_images.empty())
            return;

        const VkDependencyInfo info{
            .sType                    = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
            .memoryBarrierCount       = static_cast<uint32_t>(m_memory.size()),
            .pMemoryBarriers          = m_memory.data(),
            .bufferMemoryBarrierCount = static_cast<uint32_t>(m_buffers.size()),
            .pBufferMemoryBarriers    = m_buffers.data(),
            .imageMemoryBarrierCount  = static_cast<uint32_t>(m_images.size()),
            .pImageMemoryBarriers     = m_images.data() };

        vkCmdPipelineBarrier2(cmd, &info);

        m_memory.clear();
        m_buffers.clear();
        m_images.clear();
    }

private:
    std::vector<VkMemoryBarrier2>       m_memory;
    std::vector<VkBufferMemoryBarrier2> m_buffers;
    std::vector<VkImageMemoryBarrier2>  m_images;
};


class Tracked_Image
{
public:
    Tracked_Image(VkImage handle, Usage initial = usage::none,
                    VkImageSubresourceRange range = whole_image()) noexcept
        : m_handle(handle), m_current(initial), m_range(range) {}

    void transition(Barrier_Batch& batch, Usage next)
    {
        // A repeat of an already synchronized read needs no barrier.
        const bool covered = next.layout == m_current.layout
            && !writes(m_current.access) && !writes(next.access)
            && (next.stage & ~m_current.stage) == 0
            && (next.access & ~m_current.access) == 0;
        if (covered)
            return;

        batch.image(m_handle, m_current, next, m_range);
        m_current = next;
    }

private:
    static constexpr bool writes(VkAccessFlags2 access) noexcept
    {
        constexpr VkAccessFlags2 mask =
            VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT |
            VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_HOST_WRITE_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
        return (access & mask) != 0;
    }

    VkImage                 m_handle;
    Usage                   m_current;
    VkImageSubresourceRange m_range;
};
