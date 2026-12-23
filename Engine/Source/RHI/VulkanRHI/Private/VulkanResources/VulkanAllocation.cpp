#include "VulkanAllocation.hpp"

#include "VulkanDevice.hpp"
#include "VulkanInstance.hpp"

VmaAllocator &get_memory_allocator()
{
	static VmaAllocator memory_allocator = VK_NULL_HANDLE;
	return memory_allocator;
}

void initialize_vma_allocator(VulkanDevice& dev, VulkanInstance& inst)
{
    //set more flags
    
    VmaAllocatorCreateInfo info{};

    info.instance         = inst.get_handle();
    info.physicalDevice   = dev.get_physical_handle();
    info.device           = dev.get_logical_handle();
    info.vulkanApiVersion = inst.get_api_version();
    info.flags            = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;

    auto &allocator = get_memory_allocator();

    if(allocator == VK_NULL_HANDLE)
        VK_ASSERT_MSG
        (
            vmaCreateAllocator(
                &info,
                &get_memory_allocator()
            ),
            "Failed to create the vma allocator!"
        );
}


void destroy_vma_allocator()
{
    auto &allocator = get_memory_allocator();

    if (allocator != VK_NULL_HANDLE)
    {
        VmaTotalStatistics stats;
        vmaCalculateStatistics(allocator, &stats);

        LOG_INFO
        (
            "Total device memory leaked: {} bytes.", 
            stats.total.statistics.allocationBytes
        );

        vmaDestroyAllocator(allocator);
        allocator = VK_NULL_HANDLE;
    }
}