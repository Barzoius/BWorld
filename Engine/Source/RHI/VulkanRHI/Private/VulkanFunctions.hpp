
#pragma once

#include <vulkan/vulkan.h>

#include <string>

namespace VK
{
    // Shader objects
    extern PFN_vkCreateShadersEXT                 vkCreateShadersEXT;
    extern PFN_vkCmdBindShadersEXT                vkCmdBindShadersEXT;
    extern PFN_vkDestroyShaderEXT                 vkDestroyShaderEXT;
    extern PFN_vkGetShaderBinaryDataEXT           vkGetShaderBinaryDataEXT;
    // Extended dynamic state
    extern PFN_vkCmdSetAlphaToCoverageEnableEXT   vkCmdSetAlphaToCoverageEnableEXT;
    extern PFN_vkCmdSetColorBlendEnableEXT        vkCmdSetColorBlendEnableEXT;
    extern PFN_vkCmdSetColorWriteMaskEXT          vkCmdSetColorWriteMaskEXT;
    extern PFN_vkCmdSetCullModeEXT                vkCmdSetCullModeEXT;
    extern PFN_vkCmdSetDepthBiasEnableEXT         vkCmdSetDepthBiasEnableEXT;
    extern PFN_vkCmdSetDepthCompareOpEXT          vkCmdSetDepthCompareOpEXT;
    extern PFN_vkCmdSetDepthTestEnableEXT         vkCmdSetDepthTestEnableEXT;
    extern PFN_vkCmdSetDepthWriteEnableEXT        vkCmdSetDepthWriteEnableEXT;
    extern PFN_vkCmdSetFrontFaceEXT               vkCmdSetFrontFaceEXT;
    extern PFN_vkCmdSetPolygonModeEXT             vkCmdSetPolygonModeEXT;
    extern PFN_vkCmdSetPrimitiveRestartEnableEXT  vkCmdSetPrimitiveRestartEnableEXT;
    extern PFN_vkCmdSetPrimitiveTopologyEXT       vkCmdSetPrimitiveTopologyEXT;
    extern PFN_vkCmdSetRasterizationSamplesEXT    vkCmdSetRasterizationSamplesEXT;
    extern PFN_vkCmdSetRasterizerDiscardEnableEXT vkCmdSetRasterizerDiscardEnableEXT;
    extern PFN_vkCmdSetSampleMaskEXT              vkCmdSetSampleMaskEXT;
    extern PFN_vkCmdSetScissorWithCountEXT        vkCmdSetScissorWithCountEXT;
    extern PFN_vkCmdSetStencilTestEnableEXT       vkCmdSetStencilTestEnableEXT;
    extern PFN_vkCmdSetViewportWithCountEXT       vkCmdSetViewportWithCountEXT;
    // Vertex input
    extern PFN_vkCmdSetVertexInputEXT             vkCmdSetVertexInputEXT;
    // Descriptor heap
    extern PFN_vkWriteResourceDescriptorsEXT      vkWriteResourceDescriptorsEXT;
    extern PFN_vkCmdBindResourceHeapEXT           vkCmdBindResourceHeapEXT;
    extern PFN_vkCmdPushDataEXT                   vkCmdPushDataEXT;
    // Mesh shaders
    extern PFN_vkCmdDrawMeshTasksEXT              vkCmdDrawMeshTasksEXT;

    

    // i will have to check if they are enabled !!!
    struct EnabledExtensions
    {
        bool ShaderObject            = true;
        bool ExtendedDynamicState    = true;
        bool ExtendedDynamicState2   = true;
        bool ExtendedDynamicState3   = true;
        bool VertexInputDynamicState = true;
        bool DescriptorHeap          = true;
        bool MeshShader              = true;
    };

    
    bool load_device_fns(
        VkDevice device,
        const EnabledExtensions& extensions,
        std::string& error
    );
}
