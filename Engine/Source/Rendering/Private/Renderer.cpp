#include "../Public/Renderer.hpp"


void Renderer::initialize(RHIInterfaceType api, Window& wnd)
{

    m_RHI = initialize_RHI(api, wnd);

    m_RHI -> initialize();
}

void Renderer::render()
{
    m_RHI->begin_frame();
    m_RHI->end_frame();
}

void Renderer::shutdown()
{
    m_RHI->shutdown();
}