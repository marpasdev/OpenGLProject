/**
 * @file drawableobject.cpp
 *
 * @brief Represents an object consisting of a model, its transformation and a shader program to render it.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include <glm/gtc/matrix_transform.hpp>

#include "drawable_objects/drawableobject.h"

DrawableObject::DrawableObject(const std::shared_ptr<Model>& model, const std::shared_ptr<ShaderProgram>& program,
    const std::shared_ptr<TransformComponent>& transform,
    const std::optional<std::shared_ptr<Texture>>& texture,
    const std::optional<Material>& material)
    : model(std::move(model)), program(std::move(program)), transform(std::move(transform)),
        texture(texture), material(material) {}

std::shared_ptr<TransformComponent> DrawableObject::getTransform() const {
    return transform;
}

void DrawableObject::setTransform(std::shared_ptr<TransformComponent> t) {
    transform = t;
}

std::shared_ptr<ShaderProgram> DrawableObject::getProgram() const {
    return program;
}

void DrawableObject::setProgram(std::shared_ptr<ShaderProgram> p) {
    program = p;
}

void DrawableObject::setUniform(const std::string& name, const UniformValue& value) {
    uniforms[name] = value;
}

void DrawableObject::setUniforms() const {
    for (const auto& [name, value] : uniforms) {
        std::visit(
            [&](const auto& value) {
            program->setUniform(name, value);
        }, value);
    }

    if (texture.has_value()) {
        program->setUniform("textureUnitID", 0);
    }

    if (material.has_value()) {
        program->setUniform("shininess", material->getShininess());
        program->setUniform("specularIntensity", material->getSpecularIntensity());
    }
}

void DrawableObject::update(float deltaTime) {
    transform->update(deltaTime);
}

void DrawableObject::draw() const {
    glm::mat4 modelMatrix = transform->getMatrix();
    program->setUniform("modelMatrix", modelMatrix);

    setUniforms();

    program->use();

    if (texture.has_value()) {
        texture.value()->bind();
    }

    model->render();

    program->stopUsing();
}