#include "VulkanRHI.hpp"

#include "VulkanInstance.hpp"
#include "VulkanDevice.hpp"
#include "VulkanAllocator.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanUtils.hpp"
#include "VulkanConstants.hpp"
#include "VulkanSemaphore.hpp"
#include "VulkanCommand/VulkanCommandPool.hpp"
#include "VulkanCommand/VulkanCommandList.hpp"

#include "VulkanResources/VulkanImage.hpp"
#include "VulkanResources/VulkanImageView.hpp"


#include "VulkanSyncronization/VulkanBarrier.hpp"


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

    // m_allocator = std::make_unique<VulkanAllocator>();
    // m_allocator -> initialize(*m_device, *m_instance);

    initialize_vma_allocator(*m_device, *m_instance);

    SwapchainDescriptor desc;
    desc.width = m_window.get_framebuffer_width();
    desc.height = m_window.get_framebuffer_height();
    desc.format = Format::UNDEFINED;
    desc.mode   = ColorMode::SRGB;

    m_swapchain = std::make_unique<VulkanSwapchain>(desc, m_device->get_swapchain_details(), *this);


    m_frame_resources.resize(MAX_FRAMES_IN_FLIGHT);
    for(int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        m_frame_resources[i].s_cmd_pool = std::make_unique<VulkanCommandPool>(m_device->get_logical_handle(), 0);
        m_frame_resources[i].s_cmd_list = std::make_unique<VulkanCommandList>(m_frame_resources[i].s_cmd_pool->allocate());
    };

    m_swapchain->create_swapchain(m_device->get_logical_handle(), m_instance->get_surface());


    {
        std::unique_ptr<VulkanTexture> test_texture;

        TextureDesc depth_desc{};
        depth_desc.width       = m_swapchain->get_width();
        depth_desc.height      = m_swapchain->get_height();
        depth_desc.depth       = 1;
        depth_desc.mip_levels  = 1;
        depth_desc.array_layers = 1;
        depth_desc.sample_count = 1;

        depth_desc.dimension = TextureDimension::Tex2D;
        depth_desc.format    = Format::D32_SFLOAT_S8_UINT;

        depth_desc.usage = TextureUsage::DepthStencil |
                        TextureUsage::Sampled;

        depth_desc.initial_state = ResourceState::Undefined;
        depth_desc.keep_initial_state = false;

        depth_desc.memory_desc.access    = MemoryAccess::GpuOnly;
        depth_desc.memory_desc.dedicated = true;

        test_texture = std::make_unique<VulkanTexture>(*m_device, depth_desc);

        TextureViewDesc view_desc{test_texture.get()};
        view_desc.format     = Format::UNDEFINED; 
        view_desc.baseMip    = 0;
        view_desc.mipCount   = 1;
        view_desc.baseLayer  = 0;
        view_desc.layerCount = 1;


        std::unique_ptr<VulkanTextureView> test_view;
        test_view = std::make_unique<VulkanTextureView>(m_device->get_logical_handle(), view_desc);


    }
}

void VulkanRHI::shutdown()
{
    destroy_vma_allocator();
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

    uint32_t image_index = 0;
    //swapchain->aquire()

    VkImage swap_image = m_swapchain->get_images()[image_index];

    Barrier_Batch barriers;

    barriers.image(swap_image, usage::acquired, usage::color_attachment);
    //barrier.image(); // depth !!

    m_frame_resources[frame_index].s_cmd_pool->reset(); // add individual buffer reset too 
    m_frame_resources[frame_index].s_cmd_list->begin();

    barriers.flush(m_frame_resources[frame_index].s_cmd_list->get_buffer());


    //begin render;



    //end render


    barriers.image(swap_image,
                usage::color_attachment,  
                usage::present);       
    barriers.flush(m_frame_resources[frame_index].s_cmd_list->get_buffer());

    
    m_frame_resources[frame_index].s_cmd_list->end();

    //std::cout<<"FRAME INDEX: " << frame_index<<"\n";

}

void VulkanRHI::begin_rendering(RHIRenderingInfo info)
{
    std::cout<<"SIZE: "<< info.depthAttachment->view.texture->get_height()<<"\n";
}

void VulkanRHI::end_rendering()
{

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
    //return *m_frame_resources[m_frame_index].s_img_aquire_smph;
}