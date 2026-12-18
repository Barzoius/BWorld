#include "VulkanRHI.hpp"

#include "VulkanInstance.hpp"
#include "VulkanDevice.hpp"
#include "VulkanAllocator.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanUtils.hpp"
#include "VulkanConstants.hpp"
#include "VulkanSemaphore.hpp"

VulkanRHI::VulkanRHI(const VulkanRHIInitInfo& info)
:
DynamicRHI(info.window), m_extensions(info.extensions)
{
    
}

VulkanRHI::~VulkanRHI() = default;


void VulkanRHI::initialize()
{
    m_instance = std::make_unique<VulkanInstance>();

    m_instance->initialize(m_extensions, m_window.get_native_handle());

    m_device = std::make_unique<VulkanDevice>(*m_instance);
    m_device->initialize();

    m_allocator = std::make_unique<VulkanAllocator>();
    m_allocator -> initialize(*m_device, *m_instance);

    SwapchainDescriptor desc;
    desc.width = m_window.get_framebuffer_width();
    desc.height = m_window.get_framebuffer_height();
    desc.format = Format::UNDEFINED;
    desc.mode   = ColorMode::SRGB;

    m_swapchain = std::make_unique<VulkanSwapchain>(desc, m_device->get_swapchain_details(), *this);

    m_frame_resources.resize(MAX_FRAMES_IN_FLIGHT);
    for(int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        m_frame_resources[i].s_img_aquire_smph = std::make_unique<VulkanSemaphore>(m_device->get_logical_handle());

    m_swapchain->create_swapchain(m_device->get_logical_handle(), m_instance->get_surface());
}

void VulkanRHI::shutdown()
{
}


void VulkanRHI::begin_frame()
{
    if(m_window.update_resolution())
    {
        SwapchainDescriptor desc;
        desc.width = m_window.get_framebuffer_width();
        desc.height = m_window.get_framebuffer_height();
        desc.format = Format::UNDEFINED;
        desc.mode   = ColorMode::SRGB;
        m_swapchain->create_swapchain(m_device->get_logical_handle(), m_instance->get_surface());
    }

    const uint32_t frame_index    = m_frame_index++ % MAX_FRAMES_IN_FLIGHT;
    const uint64_t signal_value   = next_signal_value++;
    const uint64_t wait_value     = signal_value - MAX_FRAMES_IN_FLIGHT;
    
}

void VulkanRHI::end_frame()
{

} 

void VulkanRHI::present()
{

}

VulkanDevice* VulkanRHI::get_device() const
{
    return m_device.get();
}

VulkanSemaphore& VulkanRHI::get_image_acquire_semaphore() const
{
    return *m_frame_resources[m_frame_index].s_img_aquire_smph;
}