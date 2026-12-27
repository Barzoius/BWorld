#include "Random.hpp"

#include <random>

namespace _rand_
{
    thread_local std::mt19937 gen(std::random_device{}());

    template<>
    uint32_t rand<uint32_t>(uint32_t low, uint32_t high)
    {
        std::uniform_int_distribution<uint32_t> dist(low, high);
        return dist(gen);
    }

    template<>
    float rand<float>(float low, float high)
    {
        std::uniform_real_distribution<float> dist(low, high);
        return dist(gen);
    }

    template<>
    double rand<double>(double low, double high)
    {
        std::uniform_real_distribution<double> dist(low, high);
        return dist(gen);
    }

    template<>
    glm::vec2 rand_vec<glm::vec2>(float low, float high)
    {
        return {
            rand<float>(low, high),
            rand<float>(low, high)
        };
    }

    template<>
    glm::vec3 rand_vec<glm::vec3>(float low, float high)
    {
        return {
            rand<float>(low, high),
            rand<float>(low, high),
            rand<float>(low, high)
        };
    }

    template<>
    glm::vec4 rand_vec<glm::vec4>(float low, float high)
    {
        return {
            rand<float>(low, high),
            rand<float>(low, high),
            rand<float>(low, high),
            rand<float>(low, high)
        };
    }

    glm::vec3 rand_rgb_color()
    {
        return rand_vec<glm::vec3>(0.0f, 255.0f);
    }

    glm::vec3 rand_normalized_color()
    {
        return rand_vec<glm::vec3>(0.0f, 1.0f);
    }

    bool coin_flip()
    {
        return rand<uint32_t>(0, 1) == 1;
    }

    uint32_t dice_roll()
    {
        return rand<uint32_t>(1, 6);
    }
}