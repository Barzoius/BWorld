#include "../Public/Renderer.hpp"
#include "RHI/Public/RHITexture.hpp"



#include "Math/Random.hpp"

void Renderer::initialize(RHIInterfaceType api, Window& wnd)
{
    m_RHI = initialize_RHI(api, wnd);

    m_RHI -> initialize();

    uint32_t w = wnd.get_framebuffer_width();
    uint32_t h = wnd.get_framebuffer_height(); 
    // m_depth_texture = m_RHI->create_texture(texture_presets::depth_buffer(w, h));
    // m_color_texture = m_RHI->create_texture(texture_presets::color_target(w, h));

    // m_depth_view = m_RHI->create_texture_view(*m_depth_texture, {});
    // m_color_view = m_RHI->create_texture_view(*m_color_texture, {});

    // render_info.colorAttachments.push_back({ .view = m_color_view.get() });
    // render_info.depthAttachment = RHIDepthAttachment{ .view = m_depth_view.get() };

    //std::cout<<"SIZE: "<< render_info.depthAttachment->view.texture->get_height()<<"\n";

}

void Renderer::render()
{
    m_RHI->begin_frame();
    //m_RHI->begin_rendering(render_info);
    //m_RHI->end_rendering();
    m_RHI->end_frame();
}

void Renderer::shutdown()
{
    m_RHI->shutdown();
}