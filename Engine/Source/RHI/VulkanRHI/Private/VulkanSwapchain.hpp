#pragma once

#include "RHISwapchain.hpp"
#include "VulkanUtils.hpp"

#include <vulkan/vulkan.h>

class VulkanRHI;
class VulkanDevice;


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
    void create_image_views();
    
    VkSwapchainKHR get_handle() const;

    uint32_t get_height() const;
    uint32_t get_width()  const;

    std::vector<VkImage>     get_images()     const;
    std::vector<VkImageView> get_image_views() const;

    VkSemaphore get_img_acquire_smph() const;
    VkSemaphore get_render_finshed_smph() const;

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

    std::vector<VkSemaphore> m_img_acquired_smphs;
    std::vector<VkSemaphore> m_render_finished_smphs;
};