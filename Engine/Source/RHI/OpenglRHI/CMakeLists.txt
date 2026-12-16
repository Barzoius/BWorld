

add_library(OpenglRHI STATIC
    Private/OpenglRHI.cpp
    Private/OpenglRHIModule.cpp
)

target_include_directories(OpenglRHI PRIVATE
    Public
    Private
)

target_link_libraries(OpenglRHI PRIVATE
    RHI
)