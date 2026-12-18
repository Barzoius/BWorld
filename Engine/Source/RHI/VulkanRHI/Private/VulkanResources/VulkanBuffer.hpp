#pragma once

#include "ResourceConfig.hpp"
#include "Allocated.hpp"

#include "VertexSystem.hpp"

#include <memory>

class VulkanBuffer;
using BufferPtr = std::unique_ptr<VulkanBuffer>;

class VulkanDevice;


///=======================================================================///
///------------------------------BUFFER_CONFIG----------------------------///
///=======================================================================///

class BufferConfig : public RConfig<BufferConfig, VkBufferCreateInfo>
{
private:
    using ParentConfig = RConfig<BufferConfig, VkBufferCreateInfo>; 
public:
    BufferConfig(VkDeviceSize);

    Buffer    build(VulkanDevice&)     const;
    BufferPtr build_ptr(VulkanDevice&) const;

    BufferConfig & with_flags(VkBufferCreateFlags);
    BufferConfig & with_usage(VkBufferUsageFlags);
    BufferConfig & with_alignment(VkDeviceSize);

    VkDeviceSize get_alignment()       const { return m_alignment; }
    
private:
    VkDeviceSize m_alignment{0};
};

///=======================================================================///
///---------------------------------BUFFER--------------------------------///
///=======================================================================///


class VulkanBuffer : public alloc::Allocated<VkBuffer>
{
private:
    using ParentBuffer = alloc::Allocated<VkBuffer>;
public:
    VulkanBuffer()                                 = delete;
    VulkanBuffer(const VulkanBuffer &)             = delete;
	VulkanBuffer(VulkanBuffer &&other)             = default;
	VulkanBuffer & operator=(const VulkanBuffer &) = delete;
	VulkanBuffer & operator=(VulkanBuffer &&)      = default;

    VulkanBuffer(VulkanDevice&, BufferConfig const&);

    ~Buffer();

    VkDeviceAddress get_device_address() const;
    VkDeviceSize    get_size()           const;

    
    void create_vertex_buffer(DVS::VertexBuffer& vbuf);
    void create_index_buffer();
    void create_uniform_buffer();

    VkBuffer get_staging_buffer(VulkanDevice&, VkDeviceSize, const void*);
private:
    VkDeviceSize m_size = 0;
};

