#include "RHI/Public/DynamicRHI.hpp"


#include "Platform/Public/Window.hpp"

#include <iostream>

class Renderer
{
public:
    void initialize(RHIInterfaceType, Window&);
    void render();
    void shutdown();
private:
    std::unique_ptr<DynamicRHI> m_RHI;
};
