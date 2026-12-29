#include "VulkanShader.hpp"
#include "VulkanChecks.hpp"

#include "VulkanDevice.hpp"

#include "VulkanFunctions.hpp"


inline constexpr auto VK_STAGES = []<size_t... I>(std::index_sequence<I...>) {
    return std::array{ ShaderStageTraits<static_cast<ShaderType>(I)>::flag... };
}(std::make_index_sequence<static_cast<size_t>(ShaderType::COUNT)>{});


constexpr uint32_t bit(ShaderType t) { return 1u << static_cast<uint32_t>(t); }

constexpr bool is_valid_program(uint32_t mask)
{
    if (mask & bit(ShaderType::COMPUTE))
        return mask == bit(ShaderType::COMPUTE);

    const bool vertex = mask & bit(ShaderType::VERTEX);
    const bool tcs    = mask & bit(ShaderType::TCS);
    const bool tes    = mask & bit(ShaderType::TES);
    const bool geom   = mask & bit(ShaderType::GEOMETRY);
    const bool task   = mask & bit(ShaderType::TASK);
    const bool mesh   = mask & bit(ShaderType::MESH);

    if (mesh)
        return !(vertex || tcs || tes || geom); // task is optional

    return vertex && !task && tcs == tes;
}


VulkanShader::VulkanShader(const VulkanDevice& device,
                           std::span<const ShaderStageDesc> stages,
                           const VkShaderDescriptorSetAndBindingMappingInfoEXT* mapping)
    : m_device(device)
{
    // sort into pipeline order and reject duplicates.
    std::array<const ShaderStageDesc*, STAGE_COUNT> by_type{};
    for (const ShaderStageDesc& desc : stages)
    {
        const auto index = static_cast<size_t>(desc.type);
        if (by_type[index])
            throw std::runtime_error("duplicate shader stage");
        by_type[index] = &desc;
        m_stage_mask |= 1u << index;
    }

    if (stages.empty() || (has_stage(ShaderType::COMPUTE) && stages.size() > 1))
        throw std::runtime_error("invalid shader stage combination");

    std::array<VkShaderCreateInfoEXT, STAGE_COUNT> infos{};
    std::array<size_t, STAGE_COUNT>                slots{};
    uint32_t count = 0;

    for (size_t i = 0; i < STAGE_COUNT; ++i)
    {
        if (!by_type[i])
            continue;

        VkShaderCreateInfoEXT& info = infos[count];
        info.sType    = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT;
        info.pNext    = mapping;
        info.flags    = VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT;
        info.stage    = VK_STAGES[i];
        info.codeType = VK_SHADER_CODE_TYPE_SPIRV_EXT;
        info.codeSize = by_type[i]->code.size_bytes();
        info.pCode    = by_type[i]->code.data();
        info.pName    = by_type[i]->entry_point;
        slots[count++] = i;
    }

    // link and derive nextStage from what is actually present.
    if (count > 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            infos[i].flags |= VK_SHADER_CREATE_LINK_STAGE_BIT_EXT;
            infos[i].nextStage = (i + 1 < count) ? infos[i + 1].stage : 0;
        }
    }

    std::array<VkShaderEXT, STAGE_COUNT> created{};
    
    const VkResult result = VK::vkCreateShadersEXT(
        m_device.get_logical_handle(), count, infos.data(), nullptr, created.data());

    for (uint32_t i = 0; i < count; ++i)
        m_shaders[slots[i]] = created[i];

    if (result != VK_SUCCESS)
    {
        destroy(); // some handles may have been created
        throw std::runtime_error("failed to create shader objects");
    }
    else
        std::cout<<"shader success\n";
}




VulkanShader::~VulkanShader()
{
    destroy();
}


void VulkanShader::destroy()
{
    for (VkShaderEXT& shader : m_shaders)
    {
        if (shader != VK_NULL_HANDLE)
            VK::vkDestroyShaderEXT(m_device.get_logical_handle(), shader, nullptr);
        shader = VK_NULL_HANDLE;
    }
}