#pragma once
#include "glm/glm.hpp"

struct Ray
{
	Ray() = default;
	Ray(glm::vec3& origin, glm::vec3& direction) 
	{
		m_origin = origin; m_direction = direction;
	}

	glm::vec3 at(float t) { return m_origin + (m_direction * t); }
	glm::vec3 operator*(float t) { return m_origin + (m_direction * t); }

	glm::vec3 m_origin{ 0 };
	glm::vec3 m_direction{ 0 };
};