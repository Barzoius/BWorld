#pragma once

#include "RHIBuffer.hpp"
#include "VulkanAllocation.hpp"


#include <memory>


class VulkanDevice;


class VulkanBuffer : public RHIBuffer
{
public:
    VulkanBuffer()                                 = delete;
    VulkanBuffer(const VulkanBuffer &)             = delete;
	VulkanBuffer(VulkanBuffer &&other)             = default;
	VulkanBuffer & operator=(const VulkanBuffer &) = delete;
	//VulkanBuffer & operator=(VulkanBuffer &&)      = default;

    VulkanBuffer(VulkanDevice&, BufferDesc&);

    ~VulkanBuffer();

    VkDeviceAddress get_device_address() const;
    VkDeviceSize    get_size()           const;

    
    //void create_vertex_buffer(DVS::VertexBuffer& vbuf);
    void create_index_buffer();
    void create_uniform_buffer();

    VkBuffer get_staging_buffer(VulkanDevice&, VkDeviceSize, const void*);
private:

    VulkanDevice& m_device;
    VkBuffer      m_handle;
    std::unique_ptr<Allocated<VkBuffer>> m_allocation;
    VkDeviceSize        m_size = 0;

    VmaAllocationCreateInfo m_alloc_create_info = {};
    VkBufferCreateInfo      m_create_info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
};

