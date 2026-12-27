#include "RHI/Public/DynamicRHI.hpp"
#include "RHI/Public/RHIDefinitions.hpp"

#include "Platform/Public/Window.hpp"

#include "TexturePresets.hpp"

#include <iostream>

class Renderer
{
public:
    void initialize(RHIInterfaceType, Window&);
    void render();
    void shutdown();
private:
    std::unique_ptr<DynamicRHI> m_RHI;
    RHIRenderingInfo            m_info;
private:
    // std::unique_ptr<RHITexture>     m_depth_texture;
    // std::unique_ptr<RHITexture>     m_color_texture;
    // std::unique_ptr<RHITextureView> m_depth_view;
    // std::unique_ptr<RHITextureView> m_color_view;
    RHIRenderingInfo render_info;
};
