#pragma once

#include <cstdint>
#include <glm/glm.hpp>

namespace _rand_
{
    template<typename T>
    T rand(T low, T high);

    template<>
    uint32_t rand<uint32_t>(uint32_t low, uint32_t high);

    template<>
    float rand<float>(float low, float high);

    template<>
    double rand<double>(double low, double high);

    template<typename T>
    T rand_vec(float low, float high);

    template<>
    glm::vec2 rand_vec<glm::vec2>(float low, float high);

    template<>
    glm::vec3 rand_vec<glm::vec3>(float low, float high);

    template<>
    glm::vec4 rand_vec<glm::vec4>(float low, float high);

    glm::vec3 rand_rgb_color();
    glm::vec3 rand_normalized_color();

    bool coin_flip();
    uint32_t dice_roll();
}