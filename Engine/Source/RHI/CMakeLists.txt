add_library(RHI STATIC
    Private/DynamicRHI.cpp
)

add_library(RHIInit STATIC
    Private/RHIInit.cpp
)

target_include_directories(RHI PUBLIC
    Public
)

target_link_libraries(RHI PUBLIC
    glm::glm
)

add_subdirectory(VulkanRHI)
add_subdirectory(OpenglRHI)



target_include_directories(RHIInit PRIVATE
    VulkanRHI/Public
    VulkanRHI/Private
    OpenglRHI/Public
    OpenglRHI/Private
    
    ${PROJECT_SOURCE_DIR}/Engine/Source/Platform/Public
     # add anotehr Window folder so we dont include Input too
)

target_link_libraries(RHIInit PRIVATE
    RHI
    VulkanRHI
    OpenglRHI
    glm::glm
)

