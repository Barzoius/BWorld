#version 450

layout(set = 0, binding = 0) uniform Cam {
    mat4 view;
    mat4 proj;
} cam;

layout(set = 1, binding = 0) uniform Model {
    mat4 m;
} model;




layout(location = 0) in  vec3 inPosition;
layout(location = 1) in  vec3 inColor;
layout(location = 0) out vec3 fragColor;

void main() {

    gl_Position = cam.proj * cam.view * model.m * vec4(inPosition, 1.0);
    fragColor = inColor;
}