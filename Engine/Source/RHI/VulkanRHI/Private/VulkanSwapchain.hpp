#pragma once

#include "RHISwapchain.hpp"
#include "VulkanUtils.hpp"

#include <vulkan/vulkan.h>

#include <memory>

class VulkanRHI;
class VulkanDevice;
class VulkanSemaphore;


struct retired_swapchain
{
    VkSwapchainKHR s_handle = VK_NULL_HANDLE;
    std::vector<VkImageView> s_views;
    std::vector<std::unique_ptr<VulkanSemaphore>> s_render_finished;
    uint64_t s_retire_frame = 0;

    uint32_t s_generation = 0;             
    uint32_t s_logged_generation = UINT32_MAX;
};



/// !!! the sync between the capabilities extent and the descriptor sizes is doen manualy !!!


class VulkanSwapchain : public RHISwapchain
{
public:
    explicit VulkanSwapchain(const SwapchainDescriptor &, const SwapchainDetails &, VulkanRHI&);
    virtual ~VulkanSwapchain();

    void cleanup();

    void acquire()                  override;
    void present()                  override;
    void resize(uint32_t, uint32_t) override;

	void create_swapchain(const VulkanDevice&, const VkSurfaceKHR& );
    retired_swapchain recreate(const VulkanDevice&,  const VkSurfaceKHR&);
    void create_image_views();
    
    VkSwapchainKHR get_handle() const;

    uint32_t get_height() const;
    uint32_t get_width()  const;

    std::vector<VkImage>     get_images()     const;
    std::vector<VkImageView> get_image_views() const;

    VkSemaphore get_render_smph() const;

    bool has_image() const { return m_aquired; }
    bool is_dirty()  const { return m_dirty; }
    void mark_dirty()      { m_dirty = true; }

private:
    void choose_present_mode();
    void choose_extent() ;
    void choose_format();

    bool supports_surface_format(VkFormat format, VkColorSpaceKHR mode);
private:
    VulkanRHI&               m_rhi;

    VkSurfaceKHR             m_surface;
    VkSwapchainKHR           m_handle = nullptr;
    SwapchainDetails         m_details{};
    
	VkSurfaceFormatKHR       m_format;
    VkExtent2D               m_extent2D;
    VkPresentModeKHR         m_present_mode;
    
	VkFormat                 m_image_format;
	std::vector<VkImage>     m_images;
    std::vector<VkImageView> m_image_views; 

    std::vector<std::unique_ptr<VulkanSemaphore>> m_render_finished_smphs;

    bool m_aquired = false;
    bool m_dirty       = false;
};