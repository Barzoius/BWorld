#include "Camera.hpp"

Camera::Camera() { reset(); }

void Camera::reset() noexcept
{
    m_pos = glm::vec3(0.0f, 0.0f, 3.0f);

    m_yaw = -90.0f;
    m_pitch = 0.0f;

    m_front = glm::vec3(0.0f, 0.0f, -1.0f);
    m_up    = glm::vec3(0.0f, 1.0f, 0.0f);
    m_right = glm::vec3(1.0f, 0.0f, 0.0f);

    m_target = m_pos + m_front;
    m_direction = m_front;

    update();
}

void Camera::update() noexcept
{
    glm::vec3 direction;

    direction.x = cos(glm::radians(m_yaw)) *
                  cos(glm::radians(m_pitch));

    direction.y = sin(glm::radians(m_pitch));

    direction.z = sin(glm::radians(m_yaw)) *
                  cos(glm::radians(m_pitch));

    m_front = glm::normalize(direction);

    m_right = glm::normalize(
        glm::cross(m_front, glm::vec3(0.0f, 1.0f, 0.0f))
    );

    m_up = glm::normalize(
        glm::cross(m_right, m_front)
    );

    m_direction = m_front;
    m_target = m_pos + m_front;

    m_view = glm::lookAt(
        m_pos,
        m_target,
        m_up
    );
}

void Camera::translate(glm::vec3 offset) noexcept
{
    m_pos += offset;

    update();
}

void Camera::rotate(float xOffset, float yOffset) noexcept
{
    m_yaw   += xOffset * rotationSpeed;
    m_pitch += yOffset * rotationSpeed;

    // Prevent camera flipping.
    m_pitch = glm::clamp(m_pitch, -89.0f, 89.0f);

    update();
}

glm::vec3 Camera::get_pos() const noexcept { return m_pos; }

glm::mat4 Camera::get_view() const noexcept
{
    return m_view;
}

