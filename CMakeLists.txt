cmake_minimum_required(VERSION 3.24)

project(RB-FrameWork LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(USE_X11 "Use X11 instead of Wayland" ON)

add_executable(${PROJECT_NAME})



target_sources(${PROJECT_NAME} PRIVATE

    external/stb/stb_image.cpp
    
    Engine/Source/main.cpp

    #Platform source
    Engine/Source/Platform/Private/GLFWWindow.cpp
    Engine/Source/Platform/Private/SDLWindow.cpp
    Engine/Source/Platform/Private/WindowMaker.cpp

    Engine/Source/Platform/Private/Input/Keyboard.cpp
    Engine/Source/Platform/Private/Input/Mouse.cpp
    Engine/Source/Platform/Private/Input/InputMaker.cpp
    Engine/Source/Platform/Private/Input/GLFWInput.cpp


    # Rendering source
    Engine/Source/Rendering/Private/Renderer.cpp

    # Core souce
    Engine/Source/Core/Log/Private/Logger.cpp

    # Math Source
    Engine/Source/Math/Random.cpp

    # Utility source
    Engine/Source/Utility/Private/MappedFile_win32.cpp
    Engine/Source/Utility/Private/MappedFile_posix.cpp

)

if(WIN32)
    target_sources(${PROJECT_NAME} PRIVATE
        Engine/Source/Platform/Private/Native/Windows/Win32NativeWindow.cpp
        Engine/Source/Utility/Private/MappedFile_win32.cpp
    )
else()
    target_sources(${PROJECT_NAME} PRIVATE
        Engine/Source/Utility/Private/MappedFile_posix.cpp
    )

    if(UNIX AND NOT APPLE)
        if(USE_X11)
            target_sources(${PROJECT_NAME} PRIVATE
                Engine/Source/Platform/Private/Native/Linux/X11NativeWindow.cpp
            )
        else()
            target_sources(${PROJECT_NAME} PRIVATE
                Engine/Source/Platform/Private/Native/Linux/WaylandNativeWindow.cpp
            )
        endif()
    endif()
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    Engine/Source
    Engine/Source/Rendering/Public
    Engine/Source/RHI/Public
    Engine/Source/Platform/Public
    Eninge/Source/Core
    Engine/Source/Core/Log/Public
    Engine/Source/Utility/Public


)

add_subdirectory(external/glfw)
add_subdirectory(external/glm)
add_subdirectory(Engine/Source/RHI)


target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glm::glm
    RHI
    RHIInit
)


#--------------------------[COPY ASSETS TO BUILD]--------------------------#
set(ASSET_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Engine/Assets")
set(ASSET_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/Engine/Assets")

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${ASSET_SRC_DIR}"
            "${ASSET_OUT_DIR}"
    COMMENT "Copying assets..."
)
add_dependencies(${PROJECT_NAME} copy_assets)


#-----------------------[CHECK VULKAN SDK AND GLSLC]-----------------------#

# if(NOT DEFINED VULKAN_SDK_PATH)
#     if(DEFINED ENV{VULKAN_SDK})
#         set(VULKAN_SDK_PATH $ENV{VULKAN_SDK})
#     else()
#         message(FATAL_ERROR "VULKAN_SDK_PATH is not set! Set the Vulkan SDK environment variable.")
#     endif()
# endif()

# if(WIN32)
#     set(GLSLC "${VULKAN_SDK_PATH}/Bin/glslc.exe")
# elseif(UNIX)
#     set(GLSLC "$ENV{VULKAN_SDK_PATH}/bin/glslc")
# endif()

# if(NOT EXISTS "${GLSLC}")
#     message(FATAL_ERROR "glslc not found at: ${GLSLC}")
# endif()


vulkan_compile_shaders(${PROJECT_NAME}
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Engine/Shaders"
    OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/Engine/Shaders")