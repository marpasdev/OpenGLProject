/**
 * @file material.h
 *
 * @brief Declaration of the Material class, which specifies the shininess and specular intensity of a drawable object.
 *
 * @author Marek Pastva
 * 
 * @login PAS0217
 *
 * @year 2026
 **/

#ifndef MATERIAL_H
#define MATERIAL_H

class Material {
    int shininess;
    float specularIntensity;

public:
    Material(int shininess = 32, float specularIntensity = 0.5f);

    int getShininess() const;
    float getSpecularIntensity() const;

    void setShininess(int value);
    void setSpecularIntensity(float value);
};

#endif // MATERIAL_H