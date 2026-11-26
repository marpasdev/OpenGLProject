/**
 * @file beziermovement.cpp
 *
 * @brief Represents a dynamic translation that moves the object alongside the given Bezier curve.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include "transform/dynamic/beziermovement.h"

#include <glm/gtc/matrix_transform.hpp>

BezierMovement::BezierMovement(const std::vector<glm::vec3>& controlPoints, float speed)
    : Translation(controlPoints.at(0)), controlPoints(controlPoints), speed(speed) {}

void BezierMovement::update(float deltaTime) {
    // glm::vec3 directionVec = end - start;

    parameter += speed * deltaTime * static_cast<float>(direction);
    // currentPos = start + directionVec * traveled;

    if (parameter >= 1) {
        parameter = 1; 
    //     currentPos = end;
        direction = -direction;
    } else if (parameter <= 0) {
        parameter = 0;
    //     currentPos = start;
        direction = -direction;
    }

    // transform = glm::translate(glm::mat4{1.0f}, currentPos);
}