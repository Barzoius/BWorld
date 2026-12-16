#include "../Public/Renderer.hpp"


void Renderer::initialize(RHIInterfaceType api, Window& wnd)
{

    m_RHI = initialize_RHI(api, wnd);

    m_RHI -> initialize();
}

void Renderer::render()
{
}

void Renderer::shutdown()
{
    
}