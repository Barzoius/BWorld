#pragma once

#include "RHIShader.hpp"

#include <vulkan/vulkan.h>

#include <array>

class VulkanDevice;

template<ShaderType>
struct ShaderStageTraits;

template<>
struct ShaderStageTraits<ShaderType::VERTEX>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_VERTEX_BIT;
};

template<>
struct ShaderStageTraits<ShaderType::TCS>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
};

template<>
struct ShaderStageTraits<ShaderType::TES>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
};

template<>
struct ShaderStageTraits<ShaderType::GEOMETRY>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_GEOMETRY_BIT;
};

template<>
struct ShaderStageTraits<ShaderType::TASK>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_TASK_BIT_EXT;
};

template<>
struct ShaderStageTraits<ShaderType::MESH>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_MESH_BIT_EXT;
};

template<>
struct ShaderStageTraits<ShaderType::FRAGMENT>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_FRAGMENT_BIT;
};

template<>
struct ShaderStageTraits<ShaderType::COMPUTE>
{
    static constexpr VkShaderStageFlagBits flag = VK_SHADER_STAGE_COMPUTE_BIT;
};


class VulkanShader final : public RHIShader
{
public:
    VulkanShader(const VulkanDevice& device,
                 std::span<const ShaderStageDesc> stages,
                 const VkShaderDescriptorSetAndBindingMappingInfoEXT* mapping = nullptr);
    ~VulkanShader() override;

private:
    void destroy();
private:
    static constexpr size_t STAGE_COUNT = static_cast<size_t>(ShaderType::COUNT);
private:
    const VulkanDevice&                  m_device;
    std::array<VkShaderEXT, STAGE_COUNT> m_shaders{};
};