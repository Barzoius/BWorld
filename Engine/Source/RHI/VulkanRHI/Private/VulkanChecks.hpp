#pragma once

#include <vulkan/vulkan.h>

#include "../../Core/Log/Public/Logger.hpp"

const char* vk_result_to_string(VkResult result);

#define VK_FORCE_FAIL VK_ERROR_DEVICE_LOST


#define VK_ASSERT(func) do { \
    VkResult result = (func); \
    if (result != VK_SUCCESS) { \
        LOG_CRITICAL("Vulkan API call failed\n Location: {}:{}\n  Function: {}\n  Result: {}", \
            __FILE_NAME__,, __LINE__, \
            #func, \
            vk_result_to_string(result)); \
        assert(false); \
    } \
} while (false)

#define VK_NO_RESULT_MSG(message) do { \
    LOG_CRITICAL("Assertion failed:\n Location: {}:{}\n  Message: {}", \
        __FILE_NAME__, __LINE__, message); \
    assert(false); \
} while (false)

#define VK_ASSERT_MSG(func, msg) do { \
    VkResult result = (func); \
    if (result != VK_SUCCESS) { \
        LOG_CRITICAL("Vulkan API call failed\n  Location: {}:{}\n  Function: {}\n  Result: {}\n  Message: {}", \
            __FILE_NAME__, __LINE__, \
            #func, \
            vk_result_to_string(result), \
            msg); \
        assert(false); \
    } \
} while (false)


#define VK_CHECK_RETURN(func, failValue) do { \
    VkResult result = (func); \
    if (result != VK_SUCCESS) { \
        LOG_ERROR("Vulkan API call failed\n Location: {}:{}\n  Function: {}\n  Result: {}", \
            __FILE_NAME__,, __LINE__, \
            #func, \
            vk_result_to_string(result)); \
        return (failValue); \
    } \
} while (false)


#define VK_CHECK(func) do { \
    VkResult result = (func); \
    if (result != VK_SUCCESS) { \
        LOG_WARNING("Vulkan API call returned an unexpected result\n Location: {}:{}\n  Function: {}\n  Result: {}", \
            __FILE_NAME__,, __LINE__, \
            #func, \
            vk_result_to_string(result)); \
    } \
} while (false)


template <class... Args>
void sc_log(std::format_string<Args...> fmt, Args&&... args)
{
    std::cout << "[swapchain] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
}