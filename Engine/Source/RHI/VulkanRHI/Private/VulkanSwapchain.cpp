#include "VulkanSwapchain.hpp"
#include "VulkanChecks.hpp"
#include <algorithm>
#include <ranges>

#include "VulkanRHI.hpp"
#include "VulkanDevice.hpp"
#include "VulkanSemaphore.hpp"
#include "VulkanSyncronization/VulkanFence.hpp"
#include "VulkanUtils.hpp"
#include "VulkanQueue.hpp"




VulkanSwapchain::VulkanSwapchain(
    const SwapchainDescriptor & d1, 
    const SwapchainDetails    & d2,
    VulkanRHI& rhi)
: RHISwapchain(d1), m_details{d2} , m_rhi(rhi)
{
}

VulkanSwapchain::~VulkanSwapchain()
{
    for (auto view : m_image_views) 
    {
        vkDestroyImageView
        (
            m_rhi.get_device()->get_logical_handle(), 
            view, 
            nullptr
        );
    }
    m_image_views.clear();

    if (m_handle != VK_NULL_HANDLE)
    {
        vkDestroySwapchainKHR
        (
            m_rhi.get_device()->get_logical_handle(), 
            m_handle, 
            nullptr
        );
        m_handle = VK_NULL_HANDLE;
    }

}



/// []===================[ ACTION METHODS ]===================[] ///

void VulkanSwapchain::acquire()      
{
    m_aquired = false;

    const VkResult result = vkAcquireNextImageKHR
    (
        m_rhi.get_device()->get_logical_handle(), 
        m_handle, 
        UINT64_MAX, 
        m_rhi.get_acquire_semaphore().get_handle(), 
        VK_NULL_HANDLE, 
        &m_current_index
    );

    if(result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        m_dirty = true;
        return;
    }
    else if(result == VK_SUBOPTIMAL_KHR)
    {
        m_dirty = true;
    }
    else if(result != VK_SUCCESS)
        VK_NO_RESULT_MSG("Unable to acquire swap chain image");

    m_aquired = true;
}   

void VulkanSwapchain::present()   
{
    if(!m_aquired) return;

    VkSemaphore wait = m_rhi.get_render_semaphore(m_current_index).get_handle();

    VulkanFence& present_fence = m_rhi.get_present_fence();
    present_fence.reset();
    const VkFence fence = present_fence.get_hande();

    VkSwapchainPresentFenceInfoKHR fence_info
    {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_PRESENT_FENCE_INFO_KHR,
        .swapchainCount = 1,
        .pFences = &fence
    };

    VkPresentInfoKHR info
    {
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .pNext = &fence_info,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &wait,
        .swapchainCount = 1,
        .pSwapchains = &m_handle,
        .pImageIndices = &m_current_index
    };

    const VkResult result = 
    vkQueuePresentKHR(m_rhi.get_device()->get_present_queue().get_handle(), &info);
    m_aquired = false;

    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
        m_dirty = true;
    else if (result != VK_SUCCESS)
        VK_NO_RESULT_MSG("Present failed");

}   



/// []=================[ CREATION METHODS ]=================[] ///

void VulkanSwapchain::create_swapchain(const VulkanDevice& device, const VkSurfaceKHR& surface)
{

    m_details = query_swapchain_details(device.get_physical_handle(), surface);

    choose_present_mode();
    choose_extent();
    choose_format();

    uint32_t img_count = m_details.capabilities.minImageCount + 1;

    if (m_details.capabilities.maxImageCount > 0 && 
        img_count > m_details.capabilities.maxImageCount)
    {
        img_count = m_details.capabilities.maxImageCount;
    } 

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType            = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface          = surface;
    createInfo.minImageCount    = img_count;
    createInfo.imageFormat      = m_format.format;
    createInfo.imageColorSpace  = m_format.colorSpace;
    createInfo.imageExtent      = m_extent2D;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage       = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    //----need to consider queue families!!!!!!!!!!!!!!!!!!!!!!!!!
    createInfo.imageSharingMode      = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.queueFamilyIndexCount = 0; 
    createInfo.pQueueFamilyIndices   = nullptr;

    createInfo.preTransform   = m_details.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode    = m_present_mode;
    createInfo.clipped        = VK_TRUE;
    createInfo.oldSwapchain   = m_handle; // null the first time

    // const VkSwapchainKHR old_swapchain = m_handle; 
    // createInfo.oldSwapchain = old_swapchain;

    VkSwapchainKHR new_handle = VK_NULL_HANDLE;

    VK_ASSERT_MSG
    (
        vkCreateSwapchainKHR
        (
            device.get_logical_handle(), 
            &createInfo, 
            nullptr, 
            &new_handle
        ),
        "failed to create swap chain!"
    );   

    m_handle = new_handle;

    vkGetSwapchainImagesKHR(device.get_logical_handle(), m_handle, &img_count, nullptr);
    m_images.resize(img_count);
    vkGetSwapchainImagesKHR(device.get_logical_handle(), m_handle, &img_count, m_images.data());

    create_image_views();

    m_dirty = false;

}


retired_swapchain VulkanSwapchain::recreate(const VulkanDevice& device, const VkSurfaceKHR& surface)
{
    retired_swapchain old;
    old.s_handle = m_handle;
    old.s_views = std::exchange(m_image_views, {});

    create_swapchain(device, surface);
    return old;
}

void VulkanSwapchain::resize(uint32_t w, uint32_t h)
{
    m_description.width = w;
    m_description.height = h;
    m_extent2D.width = w;
    m_extent2D.height = h;
}

void VulkanSwapchain::create_image_views()
{
    m_image_views.resize(m_images.size());

    for (size_t i = 0; i < m_images.size(); i++) 
    {
        VkImageViewCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        info.image = m_images[i];

        info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        info.format = m_image_format;

        info.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        info.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        info.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        info.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

        info.subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        info.subresourceRange.baseMipLevel   = 0;
        info.subresourceRange.levelCount     = 1;
        info.subresourceRange.baseArrayLayer = 0;
        info.subresourceRange.layerCount     = 1;

        VK_ASSERT_MSG
        (
            vkCreateImageView
            (
                m_rhi.get_device()->get_logical_handle(), 
                &info, 
                nullptr, 
                &m_image_views[i]
            ),
            "Failed to create image views for swapchain!"
        ); 

    }
}

void VulkanSwapchain::choose_present_mode()
{
    if (m_details.present_modes.empty()) 
        LOG_CRITICAL("No surface present modes available");

    std::vector<VkPresentModeKHR > preffered = 
    {
        VK_PRESENT_MODE_MAILBOX_KHR,
        VK_PRESENT_MODE_FIFO_RELAXED_KHR,
        VK_PRESENT_MODE_FIFO_KHR,
        VK_PRESENT_MODE_IMMEDIATE_KHR
    };

    for(VkPresentModeKHR mode : preffered)
        for(VkPresentModeKHR available : m_details.present_modes)
        {       
            if(available == mode)
            {
                m_present_mode = mode;
                return;
            }
        }

    m_present_mode = VK_PRESENT_MODE_FIFO_KHR;
}

void VulkanSwapchain::choose_format()
{
    const auto& formats = m_details.formats;
    
    if (formats.empty()) 
        VK_NO_RESULT_MSG("No surface formats available");


    // Surface allows us to choose any format.
    const bool undefined_format =
        formats.size() == 1 &&
        formats[0].format == VK_FORMAT_UNDEFINED;

    
    const VkFormat      req_vk_format = to_vk_format(m_description.format);
    const VkColorSpaceKHR req_vk_mode = to_vk_mode(m_description.mode);

    // Try the explicitly requested format.

    if (req_vk_format != VK_FORMAT_UNDEFINED)
    {
        if (undefined_format ||
            supports_surface_format(req_vk_format, req_vk_mode))
        {
            m_format       = { req_vk_format, req_vk_mode };
            m_image_format = m_format.format;
            return;
        }
    }

    // Requested format unavailable: use color mode preferences.
    std::vector<VkFormat> priority;

    switch (m_description.mode)
    {
        case ColorMode::SRGB:
            priority = {
                VK_FORMAT_B8G8R8A8_SRGB,
                VK_FORMAT_R8G8B8A8_SRGB,
                VK_FORMAT_B8G8R8A8_UNORM,
                VK_FORMAT_R8G8B8A8_UNORM
            };
            break;

        case ColorMode::UNORM:
            priority = {
                VK_FORMAT_B8G8R8A8_UNORM,
                VK_FORMAT_R8G8B8A8_UNORM,
                VK_FORMAT_B8G8R8A8_SRGB,
                VK_FORMAT_R8G8B8A8_SRGB
            };
            break;

        case ColorMode::HDR10:
            priority = {
                VK_FORMAT_A2B10G10R10_UNORM_PACK32,
                VK_FORMAT_A2R10G10B10_UNORM_PACK32
            };
            break;

        default:
            priority = {
                VK_FORMAT_B8G8R8A8_SRGB,
                VK_FORMAT_B8G8R8A8_UNORM
            };
            break;
    }

    // Surface allows any format.
    if (undefined_format)
    {
        m_format = { priority.front(), req_vk_mode };
    }
    else
    {
        bool found = false;

        // Try preferred formats.
        for (const VkFormat wanted : priority)
        {
            if (supports_surface_format(wanted, req_vk_mode))
            {
                m_format = { wanted, req_vk_mode };
                found = true;
                break;
            }
        }

        // Try any format with the requested color space.
        if (!found)
        {
            const auto it = std::ranges::find_if(
                formats,
                [req_vk_mode](const VkSurfaceFormatKHR& available)
                {
                    return available.colorSpace == req_vk_mode;
                });

            if (it != formats.end())
            {
                m_format = *it;
                found = true;
            }
        }

        // Absolute fallback.
        if (!found)
        {
            LOG_WARNING("No preferred surface format available. Using first available format.");
            m_format = formats.front();
        }
    }

    m_image_format = m_format.format;
}

void VulkanSwapchain::choose_extent() 
{


    if(m_details.capabilities.currentExtent.width 
        != (std::numeric_limits<uint32_t>::max)()) 
    {
        m_extent2D = m_details.capabilities.currentExtent;
    } 
    else 
    {
        VkExtent2D actual_extent = 
        {
            static_cast<uint32_t>(m_description.width),
            static_cast<uint32_t>(m_description.height)
        };

        actual_extent.width = std::clamp(
            actual_extent.width, 
            m_details.capabilities.minImageExtent.width, 
            m_details.capabilities.maxImageExtent.width
        );
        actual_extent.height = std::clamp(
            actual_extent.height, 
            m_details.capabilities.minImageExtent.height, 
            m_details.capabilities.maxImageExtent.height
        );

        m_extent2D = actual_extent;
    }
}

bool VulkanSwapchain::supports_surface_format(VkFormat format, VkColorSpaceKHR mode)
{
    return std::ranges::any_of(
        m_details.formats,
        [format, mode, this](const VkSurfaceFormatKHR& available)
        {
            return available.format     == format &&
                   available.colorSpace == mode;
        }
    );
}

VkSwapchainKHR VulkanSwapchain::get_handle() const
{
    return m_handle;
}

uint32_t VulkanSwapchain::get_height() const
{
    return m_extent2D.height;
}

uint32_t VulkanSwapchain::get_width() const
{
    return m_extent2D.width;
}

std::vector<VkImage> VulkanSwapchain::get_images() const
{
    return m_images;
}

std::vector<VkImageView> VulkanSwapchain::get_image_views() const
{
    return m_image_views;
}