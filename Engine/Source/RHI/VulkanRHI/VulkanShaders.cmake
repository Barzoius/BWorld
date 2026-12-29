function(vulkan_compile_shaders target)
    cmake_parse_arguments(ARG "" "SOURCE_DIR;OUTPUT_DIR" "" ${ARGN})

    find_package(Vulkan REQUIRED COMPONENTS glslc)

    message(STATUS "glslc: ${Vulkan_GLSLC_EXECUTABLE}")

    # add the otehr shaders extsnions
    file(GLOB_RECURSE shaders CONFIGURE_DEPENDS
        "${ARG_SOURCE_DIR}/*.vert"
        "${ARG_SOURCE_DIR}/*.frag"
        "${ARG_SOURCE_DIR}/*.comp")

    set(outputs "")
    foreach(shader IN LISTS shaders)
        file(RELATIVE_PATH name "${ARG_SOURCE_DIR}" "${shader}")
        set(spv "${ARG_OUTPUT_DIR}/${name}.spv")
        get_filename_component(spv_dir "${spv}" DIRECTORY)

        add_custom_command(
            OUTPUT "${spv}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${spv_dir}"
            COMMAND Vulkan::glslc --target-env=vulkan1.3
                    -MD -MF "${spv}.d" "${shader}" -o "${spv}"
            DEPENDS "${shader}"
            DEPFILE "${spv}.d"
            COMMENT "Compiling shader ${name}"
            VERBATIM)

        list(APPEND outputs "${spv}")
    endforeach()

    add_custom_target(${target}_shaders DEPENDS ${outputs})
    add_dependencies(${target} ${target}_shaders)
endfunction()