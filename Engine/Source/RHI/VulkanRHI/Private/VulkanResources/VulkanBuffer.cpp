#include "VulkanBuffer.hpp"
#include "VulkanDevice.hpp"

// ///=======================================================================///
// ///---------------------------------BUFFER--------------------------------///
// ///=======================================================================///

VulkanBuffer::VulkanBuffer(VulkanDevice& dev, BufferDesc& desc) : RHIBuffer(desc), m_device(dev)
{

}

VulkanBuffer::~VulkanBuffer()
{

}


// VulkanBuffer::VulkanBuffer(VulkanDevice& dev, BufferConfig const& config)
// : m_size(config.get_create_info().size) 
// {
//     if (!config.get_debug_name().empty())
// 	{
// 		this->set_debug_name(config.get_debug_name());
// 	}

//     m_allocation = std::make_unique<Allocated<VkBuffer>>
//     (config.get_allocation_create_info(), nullptr, &dev);

//     VkResult result = m_allocation->create(config.get_create_info());    

//     m_allocation->set_alloc_mem_props();
// }



// VulkanBuffer::~Buffer() { this->destroy(); }

// VkDeviceAddress Buffer::get_device_address() const
// {

//     VkBufferDeviceAddressInfo addressInfo
//     {
//         .sType  = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
//         .buffer = this->get_handle()
//     };

//     return vkGetBufferDeviceAddress(get_device().get(), &addressInfo);
// }

// VkDeviceSize VulkanBuffer::get_size() const { return m_size; }



// VkBuffer VulkanBuffer::get_staging_buffer(VulkanDevice& dev, VkDeviceSize size, const void* data)
// {
//     BufferConfig config(size);
//     config
//     .with_vma_flags(VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
//     .with_usage(VK_BUFFER_USAGE_TRANSFER_SRC_BIT);

//     VulkanBuffer buffer(dev, config);

//     if(data != nullptr) buffer.update(data, size);

//     return buffer.get_handle();
// }