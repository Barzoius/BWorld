#pragma once

#include <vulkan/vulkan.h>
#include <vector>

class VulkanValidation
{
public:
    VulkanValidation() = default;
    ~VulkanValidation();

    VulkanValidation(const VulkanValidation&)             = delete;
    VulkanValidation & operator=(const VulkanValidation&) = delete;

    void check_support() const;
    void create(VkInstance instance);
    void destroy();

    bool is_enabled() const noexcept;

    void populate_create_info(
        VkDebugUtilsMessengerCreateInfoEXT& createInfo
    ) const;

    const std::vector<const char*>& get_layers() const noexcept;

private:
    bool check_layer_support() const;

void get_create_info(
    VkDebugUtilsMessengerCreateInfoEXT& createInfo
) const;

    static VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* callbackData,
        void* userData
    );

private:
    VkInstance               m_instance  = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT m_messenger = VK_NULL_HANDLE;
    
    const std::vector<const char*> m_validationLayers = {
        "VK_LAYER_KHRONOS_validation"
    };
private:
#ifdef NDEBUG
    static constexpr bool enabled = false;
#else
    static constexpr bool enabled = true;
#endif
};


static VkResult CreateDebugUtilsMessengerEXT(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT* createInfo,
    const VkAllocationCallbacks* allocator,
    VkDebugUtilsMessengerEXT* messenger)
{
    auto func = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
        vkGetInstanceProcAddr(
            instance,
            "vkCreateDebugUtilsMessengerEXT"
        )
    );

    if (!func)
        return VK_ERROR_EXTENSION_NOT_PRESENT;

    return func(instance, createInfo, allocator, messenger);
}

static void DestroyDebugUtilsMessengerEXT(
    VkInstance instance,
    VkDebugUtilsMessengerEXT messenger,
    const VkAllocationCallbacks* allocator)
{
    auto func = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
        vkGetInstanceProcAddr(
            instance,
            "vkDestroyDebugUtilsMessengerEXT"
        )
    );

    if (func) func(instance, messenger, allocator);
}