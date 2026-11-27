/**
 * @file clockobject.cpp
 *
 * @brief A drawable object representing a clock with time changing based on the given time function.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include "drawable_objects/clockobject.h"

#include <glm/gtc/matrix_transform.hpp>


ClockObject::ClockObject(const std::shared_ptr<Model>& model, const std::shared_ptr<ShaderProgram>& program, 
    const std::shared_ptr<TransformComponent>& transform, TimeHMSFunction timeFunction,
    const std::optional<std::shared_ptr<Texture>>& texture)
    : DrawableObject(model, program, transform), timeFunction(timeFunction) {}

void ClockObject::update(float deltaTime) {

	glm::ivec3 t = timeFunction();

	float secAngle = glm::radians(-static_cast<float>(t.z % 60 * 6));
	float minAngle = glm::radians(-static_cast<float>(t.y % 60 * 6) + glm::degrees(secAngle) / 60.0f);
	float hourAngle = glm::radians(-static_cast<float>(t.x % 12 * 30) + glm::degrees(minAngle) / 12.0f);

	this->setUniform("hourRot", glm::rotate(glm::mat4(1.0f), hourAngle, glm::vec3(0.0f, 0.0f, 1.0f)));							
	this->setUniform("minuteRot", glm::rotate(glm::mat4(1.0f), minAngle, glm::vec3(0.0f, 0.0f, 1.0f)));							
	this->setUniform("secondRot", glm::rotate(glm::mat4(1.0f), secAngle, glm::vec3(0.0f, 0.0f, 1.0f)));							

    DrawableObject::update(deltaTime);
}