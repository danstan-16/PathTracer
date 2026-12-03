#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // TODO: Set the ray origin.
    ray.m_origin = m_eye;

    // TODO: Calculate the ray direction.
    glm::vec3 target = m_lowerLeft + (uv.x * m_horizontal) + (uv.y * m_vertical);
    ray.m_direction = glm::normalize(target - ray.m_origin);

    return ray;
}

void Camera::CalculateViewport()
{
    // TODO: Calculate the viewport dimensions.
    float height = 2.0f;
    float width = height * m_aspectRatio;

    // TODO: Calculate the horizontal viewport vector.
    m_horizontal = m_right * width;

    // TODO: Calculate the vertical viewport vector.
    m_vertical = m_up * height;

    // TODO: Calculate the lower-left viewport position.
    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}