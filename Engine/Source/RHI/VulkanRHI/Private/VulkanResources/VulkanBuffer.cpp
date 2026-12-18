#include "VulkanBuffer.hpp"

///=======================================================================///
///------------------------------BUFFER_CONFIG----------------------------///
///=======================================================================///


BufferConfig::BufferConfig(VkDeviceSize size) 
: ParentConfig(VkBufferCreateInfo{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, nullptr, 0, size}) {}

inline VulkanBuffer BufferConfig::build(VulkanDevice& dev) const { return VulkanBuffer{dev, *this}; }

BufferPtr BufferConfig::build_ptr(VulkanDevice& dev) const
{
    return std::make_unique<VulkanBuffer>(dev, *this);
}


BufferConfig& BufferConfig::with_flags(VkBufferCreateFlags flags)
{
	this->m_create_info.flags = flags;
	return *this;
}

BufferConfig& BufferConfig::with_usage(VkBufferUsageFlags usage)
{
	this->m_create_info.usage = usage;
	return *this;
}

BufferConfig& BufferConfig::with_alignment(VkDeviceSize align)
{
	this->m_alignment = align;
	return *this;
}




///=======================================================================///
///---------------------------------BUFFER--------------------------------///
///=======================================================================///


VulkanBuffer::VulkanBuffer(VulkanDevice& dev, BufferConfig const& config)
: ParentBuffer(config.get_allocation_create_info(), nullptr, &dev),
  m_size(config.get_create_info().size) 
  {
    if (!config.get_debug_name().empty())
	{
		this->set_debug_name(config.get_debug_name());
	}

    VkResult result = create(config.get_create_info());    

    set_alloc_mem_props();
  }



VulkanBuffer::~Buffer() { this->destroy(); }

VkDeviceAddress Buffer::get_device_address() const
{

    VkBufferDeviceAddressInfo addressInfo
    {
        .sType  = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
        .buffer = this->get_handle()
    };

    return vkGetBufferDeviceAddress(get_device().get(), &addressInfo);
}

VkDeviceSize VulkanBuffer::get_size() const { return m_size; }



VkBuffer VulkanBuffer::get_staging_buffer(VulkanDevice& dev, VkDeviceSize size, const void* data)
{
    BufferConfig config(size);
    config
    .with_vma_flags(VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
    .with_usage(VK_BUFFER_USAGE_TRANSFER_SRC_BIT);

    VulkanBuffer buffer(dev, config);

    if(data != nullptr) buffer.update(data, size);

    return buffer.get_handle();
}