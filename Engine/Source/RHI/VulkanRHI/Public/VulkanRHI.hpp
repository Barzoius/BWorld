#pragma once

#include "DynamicRHI.hpp"

#include "RHIInitInfo.hpp"

#include "VulkanConstants.hpp"


#include <queue>



class VulkanInstance;
class VulkanDevice;
class VulkanSwapchain;
class VulkanSemaphore;
class VulkanFence;
class VulkanAllocator;

class VulkanCommandList;
class VulkanCommandPool;

struct retired_swapchain;

#include <memory>


class VulkanRHI : public DynamicRHI
{
public:
    explicit VulkanRHI(const VulkanRHIInitInfo&);
    ~VulkanRHI() override;
    
    void initialize() override;
    void shutdown() override;

    void begin_frame() override;
    // wait on the current frame
    // acquire the next swapchain img
    // reset semaphore
    // reset and begin buffer
    void begin_rendering(RHIRenderingInfo) override;
    void end_rendering() override;
    void end_frame()   override;
    void present()     override; // might remove this

    uint32_t frame_index() { return m_frame_index;};

    VulkanDevice*   get_device()   const;
    VulkanInstance* get_instance() const { return m_instance.get();}

    VulkanSemaphore& get_acquire_semaphore()        const;
    VulkanSemaphore& get_render_semaphore(uint32_t) const;
    VulkanFence&     get_present_fence()            const;

private:
    bool recreate_swapchain();
    void create_render_finished_smphs();
    void destroy_retired(bool);

private:
    std::vector<const char*> m_extensions;

    std::unique_ptr<VulkanInstance>  m_instance;
    std::unique_ptr<VulkanDevice>    m_device;
    std::unique_ptr<VulkanSwapchain> m_swapchain;
    std::unique_ptr<VulkanAllocator> m_allocator;

private:
    struct frame_data
    {
        std::unique_ptr<VulkanCommandPool> s_cmd_pool;
        std::unique_ptr<VulkanCommandList> s_cmd_list;
        std::unique_ptr<VulkanSemaphore>   s_img_aquire_smph; 
        std::unique_ptr<VulkanFence>       s_present_fence;

        float                              s_test_color = 0.0f;
        //maybe a fence too
    };
    std::vector<frame_data> m_frame_resources;

    std::vector<std::unique_ptr<VulkanSemaphore>> m_render_finished_smphs;

    uint32_t m_frame_index = 0;
    uint32_t m_frame_slot  = 0;
    uint64_t next_signal_value = MAX_FRAMES_IN_FLIGHT + 1;

    std::unique_ptr<VulkanSemaphore> m_CG_smph; // cpu-gpu
    //std::vector<VkSemaphore> m_render_finished_smphs;//should move to swapcha

    std::vector<retired_swapchain>  m_retired;
    uint32_t m_generation = 0;              
    uint32_t m_logged_generation = UINT32_MAX;

private:
    [[nodiscard]] bool load_vk_ext_fns();
public:
    // PFN_vkCreateShadersEXT                 vkCreateShadersEXT                 = nullptr;
    // PFN_vkCmdBindShadersEXT                vkCmdBindShadersEXT                = nullptr;
    // PFN_vkDestroyShaderEXT                 vkDestroyShaderEXT                 = nullptr;
    // PFN_vkGetShaderBinaryDataEXT           vkGetShaderBinaryDataEXT           = nullptr;

    // PFN_vkCmdSetAlphaToCoverageEnableEXT   vkCmdSetAlphaToCoverageEnableEXT   = nullptr;
    // PFN_vkCmdSetColorBlendEnableEXT        vkCmdSetColorBlendEnableEXT        = nullptr;
    // PFN_vkCmdSetColorWriteMaskEXT          vkCmdSetColorWriteMaskEXT          = nullptr;
    // PFN_vkCmdSetCullModeEXT                vkCmdSetCullModeEXT                = nullptr;
    // PFN_vkCmdSetDepthBiasEnableEXT         vkCmdSetDepthBiasEnableEXT         = nullptr;
    // PFN_vkCmdSetDepthCompareOpEXT          vkCmdSetDepthCompareOpEXT          = nullptr;
    // PFN_vkCmdSetDepthTestEnableEXT         vkCmdSetDepthTestEnableEXT         = nullptr;
    // PFN_vkCmdSetDepthWriteEnableEXT        vkCmdSetDepthWriteEnableEXT        = nullptr;
    // PFN_vkCmdSetFrontFaceEXT               vkCmdSetFrontFaceEXT               = nullptr;
    // PFN_vkCmdSetPolygonModeEXT             vkCmdSetPolygonModeEXT             = nullptr;
    // PFN_vkCmdSetPrimitiveRestartEnableEXT  vkCmdSetPrimitiveRestartEnableEXT  = nullptr;
    // PFN_vkCmdSetPrimitiveTopologyEXT       vkCmdSetPrimitiveTopologyEXT       = nullptr;
    // PFN_vkCmdSetRasterizationSamplesEXT    vkCmdSetRasterizationSamplesEXT    = nullptr;
    // PFN_vkCmdSetRasterizerDiscardEnableEXT vkCmdSetRasterizerDiscardEnableEXT = nullptr;
    // PFN_vkCmdSetSampleMaskEXT              vkCmdSetSampleMaskEXT              = nullptr;
    // PFN_vkCmdSetScissorWithCountEXT        vkCmdSetScissorWithCountEXT        = nullptr;
    // PFN_vkCmdSetStencilTestEnableEXT       vkCmdSetStencilTestEnableEXT       = nullptr;
    // PFN_vkCmdSetViewportWithCountEXT       vkCmdSetViewportWithCountEXT       = nullptr;
    
    // PFN_vkCmdSetVertexInputEXT             vkCmdSetVertexInputEXT             = nullptr;

    // PFN_vkWriteResourceDescriptorsEXT      vkWriteResourceDescriptorsEXT      = nullptr;
    // PFN_vkWriteSamplerDescriptorsEXT       vkWriteSamplerDescriptorsEXT       = nullptr;
    // PFN_vkCmdBindResourceHeapEXT           vkCmdBindResourceHeapEXT           = nullptr;
    // PFN_vkCmdPushDataEXT                   vkCmdPushDataEXT                   = nullptr;
};