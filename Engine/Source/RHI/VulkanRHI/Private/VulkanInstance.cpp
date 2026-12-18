#include "VulkanInstance.hpp"


VulkanInstance::VulkanInstance()
{
}

VulkanInstance::~VulkanInstance() = default;

void VulkanInstance::initialize(std::vector<const char*>& exts, const NativeWindowHandle& wnd)
{
    m_extensions.initialize(exts);


    m_validation.check_support();
    create_instance();
    m_validation.create(m_handle);

    create_surface(wnd);
}

void VulkanInstance::create_instance()
{
    get_instance_version();
    
    VkApplicationInfo appInfo{};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = "Renderer";
    appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.pEngineName        = "RBEngine";
    appInfo.engineVersion      = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.apiVersion         = VK_MAKE_API_VERSION(0, 
                                                    m_instance_ver.major, 
                                                    m_instance_ver.minor, 
                                                    0);
    appInfo.pNext              = nullptr;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo        = &appInfo;
    createInfo.enabledExtensionCount   = (uint32_t)m_extensions.get().size();
    createInfo.ppEnabledExtensionNames = m_extensions.get().data();


    if(m_validation.is_enabled())
    {
        VkDebugUtilsMessengerCreateInfoEXT debugInfo{};
        m_validation.populate_create_info(debugInfo);

        createInfo.enabledLayerCount   = static_cast<uint32_t>(m_validation.get_layers().size());
        createInfo.ppEnabledLayerNames = m_validation.get_layers().data();
        createInfo.pNext               = &debugInfo;
    }
    else
    {
        createInfo.enabledLayerCount   = 0;
        createInfo.ppEnabledLayerNames = nullptr;
        createInfo.pNext               = nullptr;
    }

    
    VK_ASSERT_MSG(vkCreateInstance(&createInfo, nullptr, &m_handle), 
    "Anable to create vulkan instance!");
}


void VulkanInstance::create_surface(const NativeWindowHandle& window)
{
    VkResult result = VK_ERROR_INITIALIZATION_FAILED;

#if defined(VK_USE_PLATFORM_WIN32_KHR)

    if (window.system != WindowSystem::Win32)
        throw std::runtime_error("Expected a Win32 window handle!");

    VkWin32SurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    create_info.hwnd = static_cast<HWND>(window.win32.hwnd);
    create_info.hinstance = GetModuleHandle(nullptr);

    result = vkCreateWin32SurfaceKHR(
        m_handle, &create_info, nullptr, &m_surface
    );

#elif defined(VK_USE_PLATFORM_XLIB_KHR)

    if (window.system != WindowSystem::X11)
        throw std::runtime_error("Expected an X11 window handle!");

    VkXlibSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
    create_info.dpy = static_cast<Display*>(window.x11.display);
    create_info.window = static_cast<::Window>(window.x11.window);

    result = vkCreateXlibSurfaceKHR(
        m_handle, &create_info, nullptr, &m_surface
    );

#elif defined(VK_USE_PLATFORM_WAYLAND_KHR)

    if (window.system != WindowSystem::Wayland)
        throw std::runtime_error("Expected a Wayland window handle!");

    VkWaylandSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR;
    create_info.display = static_cast<wl_display*>(window.wayland.display);
    create_info.surface = static_cast<wl_surface*>(window.wayland.surface);

    result = vkCreateWaylandSurfaceKHR(
        m_handle, &create_info, nullptr, &m_surface
    );

#else

    throw std::runtime_error("Unsupported Vulkan platform!");

#endif

    if (result != VK_SUCCESS)
        throw std::runtime_error("Failed to create Vulkan surface!");
    
    LOG_INFO("Surface created!");\
}




void VulkanInstance::get_instance_version()
{
    uint32_t instanceVer = 0;

    vkEnumerateInstanceVersion(&instanceVer);
    //VK_ASSERT_MSG(vkEnumerateInstanceVersion(&instanceVer), "no instance versions???");

    m_instance_ver.major = VK_API_VERSION_MAJOR(instanceVer);
    m_instance_ver.minor = VK_API_VERSION_MINOR(instanceVer);
    m_instance_ver.patch = VK_API_VERSION_PATCH(instanceVer);


}

uint32_t VulkanInstance::get_api_version() const
{
    return VK_MAKE_API_VERSION
    (
        0,
        m_instance_ver.major,
        m_instance_ver.minor,
        m_instance_ver.patch
    );
}


VkSurfaceKHR VulkanInstance::get_surface() const { return m_surface; }
VkInstance   VulkanInstance::get_handle()  const { return m_handle; }

