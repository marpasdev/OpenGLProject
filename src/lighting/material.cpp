/**
 * @file material.cpp
 *
 * @brief Specifies the shininess and specular intensity of a drawable object.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#include "lighting/material.h"

Material::Material(int shininess, float specularIntensity)
    : shininess(shininess), specularIntensity(specularIntensity) {}

int Material::getShininess() const {
    return this->shininess;
}

float Material::getSpecularIntensity() const {
    return this->specularIntensity;
}

void Material::setShininess(int value) {
    this->shininess = value;
}

void Material::setSpecularIntensity(float value) {
    this->specularIntensity = value;
}