cmake_minimum_required(VERSION 3.20)

project(OpenGLProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad
    PUBLIC
        ${PROJECT_SOURCE_DIR}/external/glad/include
)

add_library(stbi INTERFACE
)

target_include_directories(stbi
    INTERFACE
        ${PROJECT_SOURCE_DIR}/external/stbi
)

add_executable(OpenGLProject
    src/main.cpp
    src/shader.cpp
    src/shaderprogram.cpp

    src/transform/transformcomposite.cpp
    src/transform/transformleaf.cpp
    src/transform/static/translation.cpp
    src/transform/static/rotation.cpp
    src/transform/static/scale.cpp
    src/transform/dynamic/dynamicrotation.cpp
    src/transform/dynamic/backandforthtranslation.cpp

    src/model.cpp
    src/modelmanager.cpp
    src/scene.cpp
    src/application.cpp
    src/camera.cpp
    src/texture.cpp
    src/texturemanager.cpp
    src/skybox.cpp
    src/transform/dynamic/beziermovement.cpp
    src/observer/subject.cpp

    src/drawable_objects/drawableobject.cpp
    src/drawable_objects/clockobject.cpp

    src/lighting/pointlight.cpp
    src/lighting/material.cpp
)

target_include_directories(OpenGLProject
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(OpenGLProject
    PRIVATE
        glad
        stbi
        glfw
        assimp::assimp
        glm::glm
        OpenGL::GL
)

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:OpenGLProject>/assets

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:OpenGLProject>/shaders
)