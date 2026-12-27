#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <unordered_map>
#include <optional>
#include <algorithm>
#include <ranges>
#include <cstdint>

#include "VulkanChecks.hpp"
#include "VulkanDeviceFeatures.hpp"
#include "VulkanUtils.hpp"



class VulkanInstance;
class VulkanQueue;


static constexpr const char* REQUIRED_DEVICE_EXTENSIONS[] = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,

    VK_EXT_SHADER_OBJECT_EXTENSION_NAME,
    VK_EXT_MESH_SHADER_EXTENSION_NAME,
    VK_KHR_SWAPCHAIN_MAINTENANCE_1_EXTENSION_NAME,
    VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME
};



class VulkanDevice
{
private:
    class VulkanDeviceExtensions
    {
    private:
        friend class VulkanDevice;
    public:
        VulkanDeviceExtensions()  = default;
        ~VulkanDeviceExtensions() = default;

        void initialize();
        const std::vector<VkExtensionProperties>& get() const;
        const std::vector<const char*>& get_names() const;
    private:
        bool check_available(VkPhysicalDevice dev) const;
    private:
        std::vector<VkExtensionProperties> m_required;
        std::vector<const char*>           m_names;
    };

public:
    explicit VulkanDevice(VulkanInstance&);
    ~VulkanDevice();

    VulkanDevice(const VulkanDevice&)             = delete;
    VulkanDevice & operator=(const VulkanDevice&) = delete;

    void initialize();
    void destroy();

    [[nodiscard]] VkDevice         get_logical_handle()  const;
    [[nodiscard]] VkPhysicalDevice get_physical_handle() const;

    SwapchainDetails get_swapchain_details() const;
private:
    void pick_physical_device();
    void create_logical_device();
    
    bool is_device_suitable(VkPhysicalDevice);
    bool check_swapchain_support(VkPhysicalDevice);
    
    void find_queue_families(VkPhysicalDevice);

    void create_queues();

    void log_in_use_device_info() const;
    void log_all_devices_info()   const;



    void get_physical_device_info();
    
private:
    VulkanInstance&            m_instance;
    VkPhysicalDevice           m_phyical_handle{};
    VkDevice                   m_logical_handle{};
    VkPhysicalDeviceProperties m_properties{};
    VulkanDeviceExtensions     m_extensions;
    VulkanDeviceFeatures       m_features;

    SwapchainDetails           m_swapchain_details{};
private:
    std::unordered_map<VkPhysicalDevice, VkPhysicalDeviceProperties> m_device_log;
    std::vector<VkQueueFamilyProperties2>                            m_queue_families;
private:
    static constexpr float m_queue_priority    = 1.0f;
    static constexpr float m_graphics_priority = 1.0f;
    static constexpr float m_transfer_priority = 1.0f;
    static constexpr float m_compute_priority  = 1.0f;
private:
    struct QueueFamilyIndices {
        std::optional<uint32_t> s_graphics; 
        std::optional<uint32_t> s_present;
        std::optional<uint32_t> s_compute;  
        std::optional<uint32_t> s_transfer;

        std::optional<uint32_t> s_universal;
    
        bool is_complete() const {
            return 
            s_graphics.has_value() && 
            s_present.has_value()  &&
            s_transfer.has_value() && 
            s_compute.has_value();
        }

        bool has_universal() const {
            return s_universal.has_value();
        }

    } m_indices;

private:
    std::vector<std::unique_ptr<VulkanQueue>> m_queues;
    VulkanQueue* m_graphics_queue  = nullptr;     
    VulkanQueue* m_compute_queue   = nullptr;
    VulkanQueue* m_transfer_queue  = nullptr;
    VulkanQueue* m_present_queue   = nullptr;

    VulkanQueue* m_universal_queue = nullptr;
public:
    VulkanQueue& get_graphics_queue()  const { return *m_graphics_queue; }
    VulkanQueue& get_transfer_queue()  const { return *m_transfer_queue; }
    VulkanQueue& get_compute_queue()   const { return *m_compute_queue; }
    VulkanQueue& get_present_queue()   const { return *m_present_queue; }
    VulkanQueue& get_universal_queue() const { return *m_universal_queue; }
};