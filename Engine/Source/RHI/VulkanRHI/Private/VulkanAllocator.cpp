#include "VulkanAllocator.hpp"
#include "VulkanChecks.hpp"
#include "VulkanDevice.hpp"
#include "VulkanInstance.hpp"


VulkanAllocator::~VulkanAllocator()
{
    destroy();
}

void VulkanAllocator::initialize(VulkanDevice& device, VulkanInstance& inst)
{
    VmaAllocatorCreateInfo allocator_info{};

    allocator_info.instance         = inst.get_handle();
    allocator_info.physicalDevice   = device.get_physical_handle();
    allocator_info.device           = device.get_logical_handle();
    allocator_info.vulkanApiVersion = inst.get_api_version();

    VK_ASSERT_MSG
    (
        vmaCreateAllocator(
            &allocator_info,
            &m_allocator
        ),
        "Anable to create the vma allocator!"
    );
}

void VulkanAllocator::destroy()
{
    if (m_allocator != VK_NULL_HANDLE)
    {
        VmaTotalStatistics stats;
        vmaCalculateStatistics(m_allocator, &stats);

        LOG_INFO
        (
            "Total device memory leaked: {} bytes.", 
            stats.total.statistics.allocationBytes
        );

        vmaDestroyAllocator(m_allocator);
        m_allocator = VK_NULL_HANDLE;
    }
}