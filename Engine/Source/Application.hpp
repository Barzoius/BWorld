#pragma once
#include "Rendering/Public/Renderer.hpp"
#include <iostream>
#include <memory>

#include "Platform/Public/Window.hpp"
#include "Platform/Public/WindowMaker.hpp"
#include "Platform/Public/Input/Input.hpp"
#include "Platform/Public/Input/InputMaker.hpp"


#include "Core/Log/Public/Logger.hpp"

class Application
{
private:
    using GFXapi = RHIInterfaceType;
private:
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Input>  m_input;
    Renderer                m_renderer;
public:

    void initialize()
    {
        m_window = create_window(WindowAPI::GLFW, 1280, 720, "RBENGINE");
        LOG_INFO("Window created");
        m_input = create_input(InputAPI::GLFW, *m_window, true, true, false);
        LOG_INFO("Input System created");
        m_renderer.initialize(GFXapi::Vulkan, *m_window);
        LOG_INFO("Renderer initialized");
    }
    void run()
    {
        while (!m_window->should_close())
        {
            m_window->poll_events();

            process_input();

            m_renderer.render();
        }
        return;
    }

    void shutdown()
    {
        m_renderer.shutdown();
    }

    void process_input()
    {
         while (auto e = m_input->get_keyboard().read_key())
        {
            if (e->is_pressed())
            {
                switch (e->get_key_code())
                {
                    case Key::Escape:
                        std::cout << "CLOSE\n";
                        m_window->close();
                        break;

                    case Key::P:
                        std::cout << "WIREFRAME_MODE\n";
                        break;

                    case Key::R:
                        std::cout << "RANDOM_INT: "
                                << '\n';
                        break;

                    case Key::CapsLock:
                        std::cout << "KEY_CAPS_LOCK\n";
                        break;
                    default:
                        break;
                }
            }
        }

    }

};