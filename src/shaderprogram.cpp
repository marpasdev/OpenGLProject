/**
 * @file shaderprogram.cpp
 *
 * @brief Wraps a compiled shader program consisting of a vertex and a fragment shader.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include <glad/gl.h>

#include <iostream>

#include <glm/gtc/type_ptr.hpp>

#include "shaderprogram.h"

#include <observer/subject.h>

ShaderProgram::ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader, Camera* camera) 
    : camera(camera) {
    id = glCreateProgram();

    vertexShader.attachTo(id);
    fragmentShader.attachTo(id);

    glLinkProgram(id);

    GLint success;
    glGetProgramiv(id, GL_LINK_STATUS, &success);

    if (!success) {
        char infoLog[1024];
        glGetProgramInfoLog(id, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "Shader program linking failed:\n"
                  << infoLog << "\n";
        exit(EXIT_FAILURE);
    }

    camera->attach(this);
}

ShaderProgram::~ShaderProgram() {
    camera->detach(this);
    glDeleteProgram(id);
}

void ShaderProgram::use() const {
    glUseProgram(id);
}

void ShaderProgram::stopUsing() const {
    glUseProgram(0);
}

GLint ShaderProgram::getUniform(const std::string& name) const {
    GLint loc = glGetUniformLocation(id, name.c_str());

    if (loc == -1) {
        std::cerr << "Uniform '" << name << "' not found in shader program "
        << id << ". It may be unused or misspelled.\n";
    }

    return loc;
}

void ShaderProgram::setUniform(const std::string& name, GLfloat x) const {
    GLint loc = getUniform(name);
    
    if (loc != -1) {
        glUseProgram(id);

        glUniform1f(loc, x);

        glUseProgram(0);
    }
}

void ShaderProgram::setUniform(const std::string& name, GLint x) const {
    GLint loc = getUniform(name);
    
    if (loc != -1) {
        glUseProgram(id);

        glUniform1i(loc, x);

        glUseProgram(0);
    }
}

void ShaderProgram::setUniform(const std::string& name, const glm::vec3& v) const {
    GLint loc = getUniform(name);

    if (loc != -1) {
        glUseProgram(id);

        glUniform3f(loc, v.x, v.y, v.z);

        glUseProgram(0);
    }
}

void ShaderProgram::setUniform(const std::string& name, const glm::vec4& v) const {
    GLint loc = getUniform(name);
    
    if (loc != -1) {
        glUseProgram(id);

        glUniform4f(loc, v.x, v.y, v.z, v.w);

        glUseProgram(0);
    }
}

void ShaderProgram::setUniform(const std::string& name, const glm::mat4& m) const {
    GLint loc = getUniform(name);

    if (loc != -1) {
        glUseProgram(id);

        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));

        glUseProgram(0);
    }
}

void ShaderProgram::notify() {
    setUniform("viewMatrix", camera->getView());
    setUniform("projectionMatrix", camera->getProjection());

    if (glGetUniformLocation(this->id, "cameraPos") != -1) {
        setUniform("cameraPos", camera->getPosition());
    }
}