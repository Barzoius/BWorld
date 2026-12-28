#include "VulkanRHI.hpp"

#include "VulkanInstance.hpp"
#include "VulkanDevice.hpp"
#include "VulkanAllocator.hpp"
#include "VulkanSwapchain.hpp"
#include "VulkanUtils.hpp"
#include "VulkanConstants.hpp"
#include "VulkanSemaphore.hpp"
#include "VulkanQueue.hpp"
#include "VulkanCommand/VulkanCommandPool.hpp"
#include "VulkanCommand/VulkanCommandList.hpp"

#include "VulkanResources/VulkanImage.hpp"
#include "VulkanResources/VulkanImageView.hpp"


#include "VulkanSyncronization/VulkanBarrier.hpp"
#include "VulkanSyncronization/VulkanFence.hpp"


#include "../../Math/Random.hpp"    


VulkanRHI::VulkanRHI(const VulkanRHIInitInfo& info)
:
DynamicRHI(info.window), m_extensions(info.extensions)
{


}

VulkanRHI::~VulkanRHI() 
{
    if (m_device)
    {
        for (auto& frame : m_frame_resources)
            frame.s_present_fence->wait();

        vkDeviceWaitIdle(m_device->get_logical_handle());

        destroy_retired(true);  
    }

    m_frame_resources.clear();
    m_render_finished_smphs.clear();
    m_CG_smph.reset();
    m_swapchain.reset();
    m_device.reset();
};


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
        m_frame_resources[i].s_img_aquire_smph = std::make_unique<VulkanSemaphore>(m_device->get_logical_handle());
        m_frame_resources[i].s_test_color += 0.25f;

        m_frame_resources[i].s_present_fence = std::make_unique<VulkanFence>(m_device->get_logical_handle(), true);
    };


    m_CG_smph = std::make_unique<VulkanSemaphore>(m_device->get_logical_handle(), VK_SEMAPHORE_TYPE_TIMELINE, MAX_FRAMES_IN_FLIGHT);

    m_swapchain->create_swapchain(*m_device, m_instance->get_surface());

    create_render_finished_smphs();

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
    if (m_window.update_resolution())
        m_swapchain_dirty = true;

    if (m_swapchain_dirty && !recreate_swapchain())
        return; // minimized, try again next frame



    const uint32_t frame_index    = m_frame_index % MAX_FRAMES_IN_FLIGHT;
    const uint64_t signal_value   = next_signal_value;
    const uint64_t wait_value     = signal_value - MAX_FRAMES_IN_FLIGHT;

    m_CG_smph->wait(wait_value);
    m_frame_resources[frame_index].s_present_fence->wait();
    destroy_retired(false);


    uint32_t image_index = 0;

    VkResult acquire = vkAcquireNextImageKHR(m_device->get_logical_handle(), m_swapchain->get_handle(), UINT64_MAX, m_frame_resources[frame_index].s_img_aquire_smph->get_handle(), VK_NULL_HANDLE, &image_index);

    if (acquire == VK_ERROR_OUT_OF_DATE_KHR)
    {
        m_swapchain_dirty = true; // no image acquired, skip this frame
        return;
    }
    if (acquire == VK_SUBOPTIMAL_KHR)
        m_swapchain_dirty = true; // image wsa acquired, finish the frame
    else if (acquire != VK_SUCCESS)
        throw std::runtime_error("acquire failed");

    //swapchain->aquire()
    

    if (m_logged_generation != m_generation)
    {
        sc_log("frame {}: first use of #{}", m_frame_index, m_generation);
        m_logged_generation = m_generation;
    }

    ++m_frame_index;
    ++next_signal_value;

    VkImage swap_image = m_swapchain->get_images()[image_index];

    Barrier_Batch barriers;

    barriers.image(swap_image, usage::acquired, usage::color_attachment);
    //barrier.image(); // depth !!

    m_frame_resources[frame_index].s_cmd_pool->reset(); // add individual buffer reset too 

    ///---BEGIN---///
    m_frame_resources[frame_index].s_cmd_list->begin();

    barriers.flush(m_frame_resources[frame_index].s_cmd_list->get_buffer());



    glm::vec3 color = _rand_::rand_normalized_color();

    VkRenderingAttachmentInfo colorAttInfo
    {
        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
        .imageView = m_swapchain->get_image_views()[image_index],
        .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .clearValue{.color{{color.r, color.g, color.b, 1.0f}}}
    };

    VkImageView depthImageView = nullptr;
	VkRenderingAttachmentInfo depthAttInfo
	{
		.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
		.imageView = depthImageView,
		.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
		.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, 
		.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
		.clearValue{.depthStencil{1.0f, 0}}
	};

    VkRenderingInfo renderInfo
    {
        .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
        .renderArea
        {
            .offset{.x = 0, .y =0},
            .extent{.width = m_swapchain->get_width(), 
                    .height = m_swapchain->get_height()}
        },
        .layerCount = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments = &colorAttInfo,
        .pDepthAttachment = nullptr
    };

    //begin render;

    vkCmdBeginRendering(m_frame_resources[frame_index].s_cmd_list->get_buffer(), &renderInfo);

    m_frame_resources[frame_index].s_cmd_list->end_rendering();

    //end render


    barriers.image(swap_image,
                usage::color_attachment,  
                usage::present);       
    barriers.flush(m_frame_resources[frame_index].s_cmd_list->get_buffer());

    
    m_frame_resources[frame_index].s_cmd_list->end();


    const VkSemaphore render_finished = m_render_finished_smphs[image_index]->get_handle();

    VkSemaphoreSubmitInfo imageAcquireWaitInfo{
		.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
		.semaphore = m_frame_resources[frame_index].s_img_aquire_smph->get_handle(),
		.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT 
	};
	
    
	std::vector<VkSemaphoreSubmitInfo> semaphoreSignals{
		{ // render work completion signal
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
			.semaphore = render_finished,
			.stageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT
		},
		{ // entire frame is completed (timeline)
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
			.semaphore = m_CG_smph->get_handle(),
			.value = signal_value,
			.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT
		}
	};

    VkCommandBufferSubmitInfo cmdSubmitInfo{
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
		.commandBuffer = m_frame_resources[frame_index].s_cmd_list->get_buffer(),
	};


	VkSubmitInfo2 submitInfo{
		.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
		.waitSemaphoreInfoCount = 1,
		.pWaitSemaphoreInfos = &imageAcquireWaitInfo, 
		.commandBufferInfoCount = 1,
		.pCommandBufferInfos = &cmdSubmitInfo,
		.signalSemaphoreInfoCount = static_cast<uint32_t>(semaphoreSignals.size()),
		.pSignalSemaphoreInfos = semaphoreSignals.data()
	};


    m_device->get_graphics_queue().submit(submitInfo);

    
    const VkSwapchainKHR swapchain = m_swapchain->get_handle();

    m_frame_resources[frame_index].s_present_fence->reset();
    const VkFence fence = m_frame_resources[frame_index].s_present_fence->get_hande();

    VkSwapchainPresentFenceInfoKHR fence_info
    {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR,
        .swapchainCount = 1,
        .pFences = &fence
    };

	// present the image
	VkPresentInfoKHR presentInfo{
		.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .pNext = &fence_info,
		.waitSemaphoreCount = 1,
		.pWaitSemaphores = &render_finished, 
		.swapchainCount = 1,
		.pSwapchains = &swapchain,
		.pImageIndices = &image_index,
		.pResults = nullptr

	};

	const VkResult present = vkQueuePresentKHR(m_device->get_graphics_queue().get_handle(), &presentInfo);

    if (present == VK_ERROR_OUT_OF_DATE_KHR || present == VK_SUBOPTIMAL_KHR)
        m_swapchain_dirty = true;
    else if (present != VK_SUCCESS)
        throw std::runtime_error("present failed");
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


bool VulkanRHI::recreate_swapchain()
{
    const auto width  = m_window.get_framebuffer_width();
    const auto height = m_window.get_framebuffer_height();

    if (width == 0 || height == 0)
        return false; // stays dirty

    m_swapchain->resize(width, height);

    retired_swapchain old = m_swapchain->recreate(*m_device, m_instance->get_surface());
    old.s_render_finished = std::move(m_render_finished_smphs);
    old.s_retire_frame = m_frame_index;
    old.s_generation = m_generation++;
    sc_log("frame {}: retired #{}, created #{}", m_frame_index, old.s_generation, m_generation);
    m_retired.push_back(std::move(old));

    create_render_finished_smphs();
    m_swapchain_dirty = false;
    return true;
}

void VulkanRHI::create_render_finished_smphs()
{
    m_render_finished_smphs.clear();
    m_render_finished_smphs.resize(m_swapchain->get_images().size());
    for(auto& smph : m_render_finished_smphs)
    {
        smph = std::make_unique<VulkanSemaphore>(m_device->get_logical_handle());
    };
}

void VulkanRHI::destroy_retired(bool force)
{
    const VkDevice device = m_device->get_logical_handle();

    while (!m_retired.empty() &&
           (force || m_frame_index >= m_retired.front().s_retire_frame + MAX_FRAMES_IN_FLIGHT))
    {
        const auto& old = m_retired.front();

        sc_log("frame {}: destroy #{} (retired at {}, forced: {})",
               m_frame_index, old.s_generation, old.s_retire_frame, force);

        for (VkImageView view : old.s_views)
            vkDestroyImageView(device, view, nullptr);

        vkDestroySwapchainKHR(device, old.s_handle, nullptr);

        m_retired.erase(m_retired.begin()); 
    }
}

VulkanDevice* VulkanRHI::get_device() const
{
    return m_device.get();
}

VulkanSemaphore& VulkanRHI::get_image_acquire_semaphore() const
{
    return *m_frame_resources[m_frame_index].s_img_aquire_smph;
}

VulkanFence& VulkanRHI::get_present_finished_fence() const
{
    return *m_frame_resources[m_frame_index].s_present_fence;
}