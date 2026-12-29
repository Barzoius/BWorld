
#include "VulkanFunctions.hpp"

namespace VK
{
    // Shader objects
    PFN_vkCreateShadersEXT                vkCreateShadersEXT                  = nullptr;
    PFN_vkCmdBindShadersEXT               vkCmdBindShadersEXT                 = nullptr;
    PFN_vkDestroyShaderEXT                vkDestroyShaderEXT                  = nullptr;
    PFN_vkGetShaderBinaryDataEXT          vkGetShaderBinaryDataEXT            = nullptr;
    // Extended dynamic state
    PFN_vkCmdSetAlphaToCoverageEnableEXT   vkCmdSetAlphaToCoverageEnableEXT   = nullptr;
    PFN_vkCmdSetColorBlendEnableEXT        vkCmdSetColorBlendEnableEXT        = nullptr;
    PFN_vkCmdSetColorWriteMaskEXT          vkCmdSetColorWriteMaskEXT          = nullptr;
    PFN_vkCmdSetCullModeEXT                vkCmdSetCullModeEXT                = nullptr;
    PFN_vkCmdSetDepthBiasEnableEXT         vkCmdSetDepthBiasEnableEXT         = nullptr;
    PFN_vkCmdSetDepthCompareOpEXT          vkCmdSetDepthCompareOpEXT          = nullptr;
    PFN_vkCmdSetDepthTestEnableEXT         vkCmdSetDepthTestEnableEXT         = nullptr;
    PFN_vkCmdSetDepthWriteEnableEXT        vkCmdSetDepthWriteEnableEXT        = nullptr;
    PFN_vkCmdSetFrontFaceEXT               vkCmdSetFrontFaceEXT               = nullptr;
    PFN_vkCmdSetPolygonModeEXT             vkCmdSetPolygonModeEXT             = nullptr;
    PFN_vkCmdSetPrimitiveRestartEnableEXT  vkCmdSetPrimitiveRestartEnableEXT  = nullptr;
    PFN_vkCmdSetPrimitiveTopologyEXT       vkCmdSetPrimitiveTopologyEXT       = nullptr;
    PFN_vkCmdSetRasterizationSamplesEXT    vkCmdSetRasterizationSamplesEXT    = nullptr;
    PFN_vkCmdSetRasterizerDiscardEnableEXT vkCmdSetRasterizerDiscardEnableEXT = nullptr;
    PFN_vkCmdSetSampleMaskEXT              vkCmdSetSampleMaskEXT              = nullptr;
    PFN_vkCmdSetScissorWithCountEXT        vkCmdSetScissorWithCountEXT        = nullptr;
    PFN_vkCmdSetStencilTestEnableEXT       vkCmdSetStencilTestEnableEXT       = nullptr;
    PFN_vkCmdSetViewportWithCountEXT       vkCmdSetViewportWithCountEXT       = nullptr;
    // Vertex input
    PFN_vkCmdSetVertexInputEXT             vkCmdSetVertexInputEXT             = nullptr;
    // Descriptor heap
    PFN_vkWriteResourceDescriptorsEXT      vkWriteResourceDescriptorsEXT      = nullptr;
    PFN_vkCmdBindResourceHeapEXT           vkCmdBindResourceHeapEXT           = nullptr;
    PFN_vkCmdPushDataEXT                   vkCmdPushDataEXT                   = nullptr;
    // Mesh shaders
    PFN_vkCmdDrawMeshTasksEXT              vkCmdDrawMeshTasksEXT              = nullptr;


    bool load_device_fns(
        VkDevice device,
        const EnabledExtensions& extensions,
        std::string& error)
    {
        if (device == VK_NULL_HANDLE)
        {
            error = "Cannot load Vulkan functions: invalid VkDevice.";
            return false;
        }

        #define LOAD_EXTENSION(extension, function)                    \
            if (extensions.extension)                                  \
            {                                                          \
                function = reinterpret_cast<PFN_##function>(            \
                    vkGetDeviceProcAddr(device, #function));            \
                                                                       \
                if (!function)                                         \
                {                                                      \
                    error = "Failed to load " #function                \
                            " (extension: " #extension ")";             \
                    return false;                                      \
                }                                                      \
            }

        // Shader objects
        LOAD_EXTENSION(ShaderObject, vkCreateShadersEXT)
        LOAD_EXTENSION(ShaderObject, vkCmdBindShadersEXT)
        LOAD_EXTENSION(ShaderObject, vkDestroyShaderEXT)
        LOAD_EXTENSION(ShaderObject, vkGetShaderBinaryDataEXT)

        // Extended dynamic state
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetCullModeEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetDepthCompareOpEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetDepthTestEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetDepthWriteEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetFrontFaceEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetPrimitiveTopologyEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetScissorWithCountEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetStencilTestEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState, vkCmdSetViewportWithCountEXT)

        // Extended dynamic state 2
        LOAD_EXTENSION(ExtendedDynamicState2, vkCmdSetPrimitiveRestartEnableEXT)

        // Extended dynamic state 3
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetAlphaToCoverageEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetColorBlendEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetColorWriteMaskEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetDepthBiasEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetPolygonModeEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetRasterizationSamplesEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetRasterizerDiscardEnableEXT)
        LOAD_EXTENSION(ExtendedDynamicState3, vkCmdSetSampleMaskEXT)

        // Vertex input
        LOAD_EXTENSION(VertexInputDynamicState, vkCmdSetVertexInputEXT)

        // Descriptor heap
        LOAD_EXTENSION(DescriptorHeap, vkWriteResourceDescriptorsEXT)
        LOAD_EXTENSION(DescriptorHeap, vkCmdBindResourceHeapEXT)
        LOAD_EXTENSION(DescriptorHeap, vkCmdPushDataEXT)

        // Mesh shaders
        LOAD_EXTENSION(MeshShader, vkCmdDrawMeshTasksEXT)

        #undef LOAD_EXTENSION

        error.clear();
        return true;
    }
}
