/**
 * @file clockobject.h
 *
 * @brief Declaration of ClockObject class, which is a drawable object representing a clock with time changing based on the given time function.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#ifndef CLOCKOBJECT_H
#define CLOCKOBJECT_H

#include "drawableobject.h"

#include <glm/vec3.hpp>

using TimeHMSFunction = glm::ivec3 (*)();

class ClockObject : public DrawableObject {
    TimeHMSFunction timeFunction;

public:
    ClockObject(const std::shared_ptr<Model>& model, const std::shared_ptr<ShaderProgram>& program,
        const std::shared_ptr<TransformComponent>& transform, TimeHMSFunction timeFunction,
        const std::optional<std::shared_ptr<Texture>>& texture = std::nullopt);

    void update(float deltaTime) override;

};

#endif // CLOCKOBJECT_H