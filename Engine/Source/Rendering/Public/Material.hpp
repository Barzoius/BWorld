#pragma once

#include <glm/glm.hpp>

class Texture
{

};

class Material
{
public:
    Texture albedo_tex;
    glm::vec4 albedo = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

    Texture metalness_tex;
	float metalness = 0.0f;

	Texture roughness_tex;
	float roughness = 0.6f;

	Texture specular_tex;
	float specular = 0.5f;
};