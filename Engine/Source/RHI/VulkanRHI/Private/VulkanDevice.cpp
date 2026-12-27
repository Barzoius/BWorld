#include "VulkanDevice.hpp"
#include "VulkanInstance.hpp"

#include "VulkanChecks.hpp"

#include "VulkanQueue.hpp"

#include <algorithm>
#include <set>

VulkanDevice::VulkanDevice(VulkanInstance& i) : m_instance(i) {}


VulkanDevice::~VulkanDevice()
{
   
}

void VulkanDevice::initialize()
{
    pick_physical_device();
    // log_all_devices_info();
    log_in_use_device_info();

    m_extensions.initialize();

    m_features.query(
        m_phyical_handle,
        m_device_log[m_phyical_handle].apiVersion,
        m_extensions.get()
    );
    m_features.configure();

    create_logical_device();

    create_queues();
}

void VulkanDevice::destroy()
{

}

SwapchainDetails VulkanDevice::get_swapchain_details() const
{
    return m_swapchain_details;
}

VkDevice VulkanDevice::get_logical_handle() const
{
    return m_logical_handle;
}

VkPhysicalDevice VulkanDevice::get_physical_handle() const
{
    return m_phyical_handle;
}

void VulkanDevice::pick_physical_device()
{
    uint32_t device_count = 0;

    VK_ASSERT_MSG
    (
        vkEnumeratePhysicalDevices
        (
            m_instance.get_handle(), 
            &device_count, 
            nullptr
        ), 
        "Failed to get a physical device count!"
    );

    if (device_count == 0) 
        LOG_CRITICAL("Failed to find a device with Vulkan support!");
    
    std::vector<VkPhysicalDevice> devices(device_count);

    VK_ASSERT_MSG
    (
        vkEnumeratePhysicalDevices
        (
            m_instance.get_handle(), 
            &device_count, 
            devices.data()
        ),
        "Failed to retrive physical devices!"
    );

    for (const auto& device : devices)
    {
        m_device_log[device] = {};
        vkGetPhysicalDeviceProperties
        (
            device,
            &m_device_log[device]
        );

        if (is_device_suitable(device)) 
        {
            m_phyical_handle = device;
        }
    }

    if (m_phyical_handle == VK_NULL_HANDLE) 
        LOG_CRITICAL("Failed to find a suitable device!");
}

void VulkanDevice::create_logical_device()
{

    std::set<uint32_t> unique_families;

    if (m_indices.s_graphics)  unique_families.insert(*m_indices.s_graphics);
    if (m_indices.s_present)   unique_families.insert(*m_indices.s_present);
    if (m_indices.s_transfer)  unique_families.insert(*m_indices.s_transfer);
    if (m_indices.s_compute)   unique_families.insert(*m_indices.s_compute);
    if (m_indices.s_universal) unique_families.insert(*m_indices.s_universal);

    std::vector<VkDeviceQueueCreateInfo> queue_create_infos;
    queue_create_infos.reserve(unique_families.size());

    for (uint32_t index : unique_families)
    {
        VkDeviceQueueCreateInfo info{};
        info.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        info.queueFamilyIndex = index;
        info.queueCount       = 1;
        info.pQueuePriorities = &m_queue_priority;

        queue_create_infos.push_back(info);
    }

    VkDeviceCreateInfo create_info{};
    create_info.sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    create_info.pNext                   = &m_features.get_enabled();
    create_info.pEnabledFeatures        = nullptr;

    create_info.pQueueCreateInfos       = queue_create_infos.data();
    create_info.queueCreateInfoCount    = (uint32_t)queue_create_infos.size();

    create_info.enabledLayerCount       = 0;
    create_info.ppEnabledLayerNames     = NULL;


    create_info.enabledExtensionCount   = static_cast<uint32_t>(m_extensions.get_names().size());
    create_info.ppEnabledExtensionNames = m_extensions.get_names().data();


    VK_ASSERT_MSG
    (
        vkCreateDevice
        (
            m_phyical_handle, 
            &create_info, 
            nullptr, 
            &m_logical_handle
        ), 
        "Unable to create the vulkan logical device!"
    );

}


bool VulkanDevice::is_device_suitable(VkPhysicalDevice dev)
{
    bool extensions_supported = m_extensions.check_available(dev); 
    bool swapchain_supported  = check_swapchain_support(dev);
    find_queue_families(dev);
    return m_indices.is_complete() && extensions_supported && swapchain_supported;
}

bool VulkanDevice::check_swapchain_support(VkPhysicalDevice device)
{

    VK_ASSERT_MSG
    (
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR
        (
            device, 
            m_instance.get_surface(), 
            &m_swapchain_details.capabilities
        ),
        "No vulkan surface capabilites!"
    );

    uint32_t format_count = 0;
    VK_ASSERT_MSG
    (
        vkGetPhysicalDeviceSurfaceFormatsKHR
        (
            device, 
            m_instance.get_surface(), 
            &format_count,
            nullptr
        ),
        "No vulkan surface format count!"
    );

    if (format_count != 0)
    {
        m_swapchain_details.formats.resize(format_count);

        VK_ASSERT_MSG
        (
            vkGetPhysicalDeviceSurfaceFormatsKHR
            (
                device, 
                m_instance.get_surface(), 
                &format_count,
                m_swapchain_details.formats.data()
            ),
            "No vulkan surface formats!"
        );
    }

    uint32_t present_mode_count = 0;

    VK_ASSERT_MSG
    (
        vkGetPhysicalDeviceSurfacePresentModesKHR
        (
            device, 
            m_instance.get_surface(), 
            &present_mode_count,
            nullptr
        ),
        "No vulkan surface present mode count!"
    );

    if (present_mode_count != 0)
    {
        m_swapchain_details.present_modes.resize(present_mode_count);

        VK_ASSERT_MSG
        (
            vkGetPhysicalDeviceSurfacePresentModesKHR
            (
                device, 
                m_instance.get_surface(), 
                &present_mode_count,
                m_swapchain_details.present_modes.data()
            ),
            "No vulkan surface present modes!"
        );
    }

    return !m_swapchain_details.formats.empty() && 
           !m_swapchain_details.present_modes.empty();
}


void VulkanDevice::create_queues()
{
    const std::set<uint32_t> families = 
    {
        m_indices.s_graphics.value(), 
        m_indices.s_compute.value(),
        m_indices.s_present.value(), 
        m_indices.s_transfer.value(),
        m_indices.s_universal.value()
    };

    std::cout<<"SIZE: "<< families.size() <<"\n";

    std::vector<VkDeviceQueueCreateInfo> queue_infos;
    for (uint32_t family : families)
    {
        VkDeviceQueueCreateInfo info
        { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
        info.queueFamilyIndex = family;
        info.queueCount = 1; // maybe make this configurable 
        info.pQueuePriorities = &m_queue_priority;
        queue_infos.push_back(info);
    }

    std::unordered_map<uint32_t, VulkanQueue*> by_family;

    for (uint32_t family : families)
    {
        auto& queue = m_queues.emplace_back
        (std::make_unique<VulkanQueue>(m_logical_handle, family));
        by_family.emplace(family, queue.get());
    }


    m_graphics_queue  = by_family.at(m_indices.s_graphics.value());
    m_compute_queue   = by_family.at(m_indices.s_compute.value());
    m_transfer_queue  = by_family.at(m_indices.s_transfer.value());
    m_present_queue   = by_family.at(m_indices.s_present.value());

    m_universal_queue = by_family.at(m_indices.s_universal.value());

}


void VulkanDevice::find_queue_families(VkPhysicalDevice device)
{
    m_indices = {};

    uint32_t count = 0;

    vkGetPhysicalDeviceQueueFamilyProperties2(
        device, &count, nullptr
    );

    m_queue_families.resize(count);

    for (auto& q : m_queue_families)
        q.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;

    vkGetPhysicalDeviceQueueFamilyProperties2(
        device, &count, m_queue_families.data()
    );

    // ---------------------------------------------
    // QUEUE FAMILY DISCOVERY
    // ---------------------------------------------

    for (uint32_t i = 0; i < count; ++i)
    {
        const auto& properties =
            m_queue_families[i].queueFamilyProperties;

        if (properties.queueCount == 0)
            continue;

        const auto flags = properties.queueFlags;

        const bool graphics = flags & VK_QUEUE_GRAPHICS_BIT;
        const bool compute  = flags & VK_QUEUE_COMPUTE_BIT;

        const bool transfer =
            (flags & VK_QUEUE_TRANSFER_BIT) || graphics || compute;

        VkBool32 present = VK_FALSE;

        VK_ASSERT_MSG
        (
            vkGetPhysicalDeviceSurfaceSupportKHR
            (
                device, 
                i,
                m_instance.get_surface(), 
                &present
            ),
            "Failed to query queue presentation support!"
        );

        // -----------------------------------------
        // UNIVERSAL QUEUE
        // -----------------------------------------

        if (graphics && compute && transfer && present)
        {
            if (!m_indices.s_universal.has_value())
                m_indices.s_universal = i;
        }

        // -----------------------------------------
        // GRAPHICS + PRESENT
        // -----------------------------------------

        if (graphics && present)
        {
            if (!m_indices.s_graphics.has_value())
            {
                m_indices.s_graphics = i;
                m_indices.s_present = i;
            }
        }

        // -----------------------------------------
        // DEDICATED COMPUTE
        // -----------------------------------------

        if (compute && !graphics)
        {
            if (!m_indices.s_compute.has_value())
                m_indices.s_compute = i;
        }

        // -----------------------------------------
        // DEDICATED TRANSFER
        // -----------------------------------------

        if (transfer && !graphics && !compute)
        {
            if (!m_indices.s_transfer.has_value())
                m_indices.s_transfer = i;
        }
    }

    // ---------------------------------------------
    // FALLBACK: GRAPHICS / PRESENT
    // ---------------------------------------------

    if (!m_indices.s_graphics.has_value())
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            const auto& q =
                m_queue_families[i].queueFamilyProperties;

            if (q.queueCount == 0)
                continue;

            const bool graphics =
                q.queueFlags & VK_QUEUE_GRAPHICS_BIT;

            if (!graphics)
                continue;

            VkBool32 present = VK_FALSE;

            VK_ASSERT_MSG
            (
                vkGetPhysicalDeviceSurfaceSupportKHR
                (
                    device, 
                    i, 
                    m_instance.get_surface(), 
                    &present
                ),
                "Failed to query queue presentation support!"
            );

            if (present)
            {
                m_indices.s_graphics = i;
                m_indices.s_present = i;
                break;
            }
        }
    }

    // ---------------------------------------------
    // FALLBACK: COMPUTE
    // ---------------------------------------------

    if (!m_indices.s_compute.has_value())
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            const auto& q =
                m_queue_families[i].queueFamilyProperties;

            if (q.queueCount > 0 &&
                (q.queueFlags & VK_QUEUE_COMPUTE_BIT))
            {
                m_indices.s_compute = i;
                break;
            }
        }
    }

    // ---------------------------------------------
    // FALLBACK: TRANSFER
    // ---------------------------------------------

    if (!m_indices.s_transfer.has_value())
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            const auto& q =
                m_queue_families[i].queueFamilyProperties;

            const auto flags = q.queueFlags;

            const bool supports_transfer =
                (flags & VK_QUEUE_TRANSFER_BIT) ||
                (flags & VK_QUEUE_GRAPHICS_BIT) ||
                (flags & VK_QUEUE_COMPUTE_BIT);

            if (q.queueCount > 0 && supports_transfer)
            {
                m_indices.s_transfer = i;
                break;
            }
        }
    }


    // if (!m_indices.s_universal.has_value())
    //     LOG_INFO("No universal queue family found!");

    if (!m_indices.is_complete())
        LOG_WARNING("Physical device does not support all required queue operations!");
}


void VulkanDevice::log_all_devices_info() const
{
    for(auto& d : m_device_log)
    {
        const char* deviceType = "Unknown";

        switch (d.second.deviceType)
        {
            case VK_PHYSICAL_DEVICE_TYPE_OTHER:
                deviceType = "Other";
                break;

            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
                deviceType = "Integrated GPU";
                break;

            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
                deviceType = "Discrete GPU";
                break;

            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
                deviceType = "Virtual GPU";
                break;

            case VK_PHYSICAL_DEVICE_TYPE_CPU:
                deviceType = "CPU";
                break;

            default:
                break;
        }

        LOG_INFO("========== Vulkan Device ==========");
        LOG_INFO("GPU: {}", d.second.deviceName);
        LOG_INFO("Device Type: {}", deviceType);
        LOG_INFO("Vendor ID: 0x{:X}", d.second.vendorID);
        LOG_INFO("Device ID: 0x{:X}", d.second.deviceID);

        LOG_INFO(
            "Vulkan API: {}.{}.{}",
            VK_VERSION_MAJOR(d.second.apiVersion),
            VK_VERSION_MINOR(d.second.apiVersion),
            VK_VERSION_PATCH(d.second.apiVersion)
        );

        LOG_INFO("Driver version: {}", d.second.driverVersion);

        // {
        //     LOG_INFO("-------------- Limits --------------");

        //     LOG_INFO(
        //         "Max 2D Image Dimension: {}",
        //         d.second.limits.maxImageDimension2D
        //     );

        //     LOG_INFO(
        //         "Max Uniform Buffer Range: {} bytes",
        //         d.second.limits.maxUniformBufferRange
        //     );

        //     LOG_INFO(
        //         "Max Storage Buffer Range: {} bytes",
        //         d.second.limits.maxStorageBufferRange
        //     );

        //     LOG_INFO(
        //         "Max Push Constants Size: {} bytes",
        //         d.second.limits.maxPushConstantsSize
        //     );

        //     LOG_INFO(
        //         "Max Bound Descriptor Sets: {}",
        //         d.second.limits.maxBoundDescriptorSets
        //     );

        //     LOG_INFO(
        //         "Max Vertex Input Attributes: {}",
        //         d.second.limits.maxVertexInputAttributes
        //     );

        //     LOG_INFO(
        //         "Max Vertex Input Bindings: {}",
        //         d.second.limits.maxVertexInputBindings
        //     );

        //     LOG_INFO(
        //         "Max Viewports: {}",
        //         d.second.limits.maxViewports
        //     );

        //     LOG_INFO(
        //         "Max Color Attachments: {}",
        //         d.second.limits.maxColorAttachments
        //     );

        //     LOG_INFO(
        //         "Max Compute Work Group Count: [{}, {}, {}]",
        //         d.second.limits.maxComputeWorkGroupCount[0],
        //         d.second.limits.maxComputeWorkGroupCount[1],
        //         d.second.limits.maxComputeWorkGroupCount[2]
        //     );

        //     LOG_INFO(
        //         "Max Compute Work Group Size: [{}, {}, {}]",
        //         d.second.limits.maxComputeWorkGroupSize[0],
        //         d.second.limits.maxComputeWorkGroupSize[1],
        //         d.second.limits.maxComputeWorkGroupSize[2]
        //     );
        // }


        LOG_INFO("===================================");
    }
}


void VulkanDevice::log_in_use_device_info() const
{
    auto& props = m_device_log.at(m_phyical_handle);

    const char* deviceType = "Unknown";

    switch (props.deviceType)
    {
        case VK_PHYSICAL_DEVICE_TYPE_OTHER:
            deviceType = "Other";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            deviceType = "Integrated GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            deviceType = "Discrete GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
            deviceType = "Virtual GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_CPU:
            deviceType = "CPU";
            break;

        default:
            break;
    }

    LOG_INFO("========== Vulkan Device ==========");
    LOG_INFO("GPU: {}", props.deviceName);
    LOG_INFO("Device Type: {}", deviceType);
    LOG_INFO("Vendor ID: 0x{:X}", props.vendorID);
    LOG_INFO("Device ID: 0x{:X}", props.deviceID);

    LOG_INFO(
        "Vulkan API: {}.{}.{}",
        VK_VERSION_MAJOR(props.apiVersion),
        VK_VERSION_MINOR(props.apiVersion),
        VK_VERSION_PATCH(props.apiVersion)
    );

    LOG_INFO("Driver version: {}", props.driverVersion);

    LOG_INFO("Graphics  queue index: {}", m_indices.s_graphics.value());
    LOG_INFO("Present   queue index: {}", m_indices.s_present.value());
    LOG_INFO("Transfer  queue index: {}", m_indices.s_transfer.value());
    LOG_INFO("Compute   queue index: {}", m_indices.s_compute.value());
    if(m_indices.has_universal())
        LOG_INFO("Universal queue index: {}", m_indices.s_universal.value());

    LOG_INFO("===================================");
}



void VulkanDevice::VulkanDeviceExtensions::initialize()
{
    m_required.clear();
    m_names.clear();

    m_required.reserve(std::size(REQUIRED_DEVICE_EXTENSIONS));
    m_names.reserve(std::size(REQUIRED_DEVICE_EXTENSIONS));

    for (const char* name : REQUIRED_DEVICE_EXTENSIONS)
    {
        VkExtensionProperties extension{};
        std::copy
        (
            name,
            name + std::strlen(name) + 1,
            extension.extensionName
        );
        m_required.push_back(extension);
        m_names.push_back(name);
    }
}

const std::vector<VkExtensionProperties>& VulkanDevice::VulkanDeviceExtensions::get() const
{
    return m_required;
}

const std::vector<const char*>& VulkanDevice::VulkanDeviceExtensions::get_names() const
{
    return m_names;
}

bool VulkanDevice::VulkanDeviceExtensions::check_available(VkPhysicalDevice dev) const
{
    uint32_t count;

    VK_ASSERT_MSG
    (
        vkEnumerateDeviceExtensionProperties
        (
            dev, 
            nullptr, 
            &count, 
            nullptr
        ), 
        "Failed to get device extension count!"
    );

    std::vector<VkExtensionProperties> extensions(count);

    VK_ASSERT_MSG
    (
        vkEnumerateDeviceExtensionProperties
        (
            dev, 
            nullptr, 
            &count, 
            extensions.data()
        ),
        "Failed to get device extensions!"
    );

    return std::ranges::all_of
    (
        m_required,
        [&](const VkExtensionProperties& required)
        {
            return std::ranges::any_of(
                extensions,
                [&](const VkExtensionProperties& available)
                {
                    return std::strcmp(
                        required.extensionName,
                        available.extensionName
                    ) == 0;
                }
            );
        }
    );

}
