#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <algorithm>

#include "NativeWindowHandle.hpp"
#include "VulkanValidation.hpp"

#include "VulkanChecks.hpp"


static constexpr const char* REQUIRED_EXTENSIONS[] = {
    VK_KHR_SURFACE_EXTENSION_NAME,
    VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME,
    VK_KHR_SURFACE_MAINTENANCE_1_EXTENSION_NAME
};

class VulkanInstance
{
private:
    class VulkanInstanceExtensions
    {
    public:
        VulkanInstanceExtensions()  = default;
        ~VulkanInstanceExtensions() = default;

        void initialize(const std::vector<const char*>& exts)
        {
            m_required = exts;
            m_required.insert(
                m_required.end(),
                std::begin(REQUIRED_EXTENSIONS),
                std::end(REQUIRED_EXTENSIONS)
            );

            if (m_validation_layer)
                m_required.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

            check_available();
        }
        const std::vector<const char*>& get() const
        {
            return m_required;
        }
    private:
        bool check_available() const
        {
            uint32_t count = 0;
            vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr);
            std::vector<VkExtensionProperties> extensions(count);
            vkEnumerateInstanceExtensionProperties(nullptr, &count, extensions.data());

            bool all_available = true;

            for (const char* required : m_required)
            {
                const bool available = std::ranges::any_of(
                    extensions,
                    [required](const VkExtensionProperties& ext)
                    {
                        return std::strcmp(ext.extensionName, required) == 0;
                    }
                );
                if (!available)
                {
                    VK_NO_RESULT_MSG("Missing Vulkan instance extension: {}");
                    all_available = false;
                }
            }

            return all_available;
        }
    private:
        std::vector<const char*> m_required;
        bool                     m_validation_layer = true;    
    };
public:
    VulkanInstance();
    ~VulkanInstance();

    VulkanInstance(const VulkanInstance&)             = delete;
    VulkanInstance & operator=(const VulkanInstance&) = delete;

    [[nodiscard]] VkSurfaceKHR get_surface() const;
    [[nodiscard]] VkInstance   get_handle()         const;

    void initialize(std::vector<const char*>&, const NativeWindowHandle&);

    uint32_t get_api_version() const;

private:
    void create_surface(const NativeWindowHandle&);
    void create_instance();
    void get_instance_version();
private:
    VkInstance               m_handle = VK_NULL_HANDLE;
    VkSurfaceKHR             m_surface;
    VulkanValidation         m_validation;
    
    VulkanInstanceExtensions m_extensions;

    struct {
        uint32_t major = 0;
        uint32_t minor = 0;
        uint32_t patch = 0;
    }m_instance_ver;
};