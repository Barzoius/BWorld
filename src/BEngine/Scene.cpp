#include "Engine.hpp"
#include "Scene.hpp"

#include "Utils/Utils.hpp"

#include <filesystem>

#include "iostream"


#include "Shapes/Cube.hpp"
#include "Shapes/Sphere.hpp"
#include "Shapes/Square.hpp"
#include "Shapes/Model.hpp"




const std::string MODEL_PATH = "Media/Models/suzanne.obj";

void Scene::loadModel() 
{
    
}

Scene::Scene()
{
    std::cout << "Working directory: "
          << std::filesystem::current_path() << '\n';
          
    loadModel();

    window = Engine::GetWindow();

    IndexedMesh square_mesh = Square::make_colored();
    IndexedMesh cube_mesh = Cube::make_colored();
    IndexedMesh sphere_mesh = Sphere::make();
    IndexedMesh suzanne =  Model::make(MODEL_PATH);

    objects.emplace_back(RenderObject{
        .id = 0,
        .mesh = &square_mesh,
        .material = {},
        .model = {.x = -150}
    });


    objects.emplace_back(RenderObject{
        .id = 1,
        .mesh = &cube_mesh,
        .material = {},
        .model = {.x = -50}
    });

    objects.emplace_back(RenderObject{
        .id = 2,
        .mesh = &suzanne,
        .material = {},
        .model = {.x = 0}
    });

    objects.emplace_back(RenderObject{
        .id = 3,
        .mesh = &cube_mesh,
        .material = {},
        .model = {.x = 100}
    });

    for(auto& obj : objects)
    {
        Engine::GetRenderer()->Submit(obj);
        std::cout<<"OBJ: "<<obj.id<<"\n";
    }

    if (glfwRawMouseMotionSupported())
    {
        glfwSetInputMode(
            window->GetHandle(),
            GLFW_RAW_MOUSE_MOTION,
            GLFW_TRUE
        );

        window->mouse.enable_raw();
    }

}


void Scene::Run()
{
    if (!window)
        return;
    while (!window->should_close())
        Update();

}



void Scene::Update()
{
    const float dt = timer.mark();

    // 1. Process window events.
    window->poll_events();

    // 2. Handle window resizing.
    if (window->was_resized())
    {
        Engine::GetRenderer()->UpdateResolution({
            window->specs.wnd_width,
            window->specs.wnd_height
        });

        window->clear_resize_flag();
    }

    // 3. Process discrete keyboard events.
    while (auto e = window->keyboard.read_key())
    {
        if (e->is_pressed())
        {
            switch (e->get_code())
            {
                case GLFW_KEY_ESCAPE:
                    window->close();
                    break;

                case GLFW_KEY_P:
                    std::cout << "WIREFRAME_MODE\n";
                    break;

                case GLFW_KEY_R:
                    std::cout << "RANDOM_INT: "
                              << bengine_rand::rand<uint32_t>(0, 100)
                              << '\n';
                    break;

                case GLFW_KEY_CAPS_LOCK:
                    std::cout << "KEY_CAPS_LOCK\n";
                    break;
            }
        }
    }

    while (auto delta = window->mouse.read_raw_delta())
    {
        camera.rotate(
            static_cast<float>(delta->x),
            static_cast<float>(delta->y)
        );
    }

    // 4. Calculate continuous camera movement.
    const float velocity = 5.0f * dt;

    glm::vec3 movement(0.0f);

    if (window->keyboard.key_is_pressed(GLFW_KEY_W))
        movement += camera.m_front;

    if (window->keyboard.key_is_pressed(GLFW_KEY_S))
        movement -= camera.m_front;

    if (window->keyboard.key_is_pressed(GLFW_KEY_A))
        movement -= camera.m_right;

    if (window->keyboard.key_is_pressed(GLFW_KEY_D))
        movement += camera.m_right;

    if (window->keyboard.key_is_pressed(GLFW_KEY_Q))
        movement += glm::vec3(0.0f, 1.0f, 0.0f);

    if (window->keyboard.key_is_pressed(GLFW_KEY_E))
        movement -= glm::vec3(0.0f, 1.0f, 0.0f);

    // 5. Normalize movement to avoid faster diagonal movement.
    if (glm::length(movement) > 0.0f)
    {
        movement = glm::normalize(movement) * velocity;

        camera.translate(movement);
    }

    // 6. Update renderer camera.
    Engine::GetRenderer()->update_camera(camera.get_view());

    // 7. Render.
    Engine::GetRenderer()->RenderFrame();
}



void Scene::Exit()
{

}