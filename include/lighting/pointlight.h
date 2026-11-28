/**
 * @file pointlight.h
 *
 * @brief Declaration of the Lighting class.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#ifndef POINTLIGHT_H
#define POINTLIGHT_H

#include <glm/vec3.hpp>

class PointLight {
    glm::vec3 position = glm::vec3{0.0f};
    glm::vec3 color = glm::vec3{1.0f};
    float intensity = 1.0f;

public:
    PointLight(const glm::vec3& position, const glm::vec3& color, float intensity = 1.0f);
};

#endif // POINTLIGHT_H