/**
 * @file beziermovement.h
 *
 * @brief Declaration of BezierMovement class, which represents a dynamic translation that moves the object alongside the given Bezier curve.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#ifndef BEZIERMOVEMENT_H
#define BEZIERMOVEMENT_H

#include <vector>

#include <glm/vec3.hpp>
#include "transform/static/translation.h"

class BezierMovement : public Translation {
    // TODO: possibly replace with:
    // std::vector<std::array<glm::vec3, 4>>
    // check for empty
    std::vector<glm::vec3> controlPoints;
    int direction = 1;
    float speed;
    float parameter = 0;

public:
    BezierMovement(const std::vector<glm::vec3>& controlPoints, float speed);

    void update(float deltaTime) override;
};

#endif // BEZIERMOVEMENT_H