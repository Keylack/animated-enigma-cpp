#ifndef OBJECT3D_HPP
#define OBJECT3D_HPP

#include "Camera.hpp"
#include <cmath>

struct Object3D{
    virtual bool intersect(const Rayon& ray, float& t) const = 0;
    virtual Vec3 get_normal(const Vec3& point) const = 0;

    virtual ~Object3D() = default;
};


struct Sphere : public Object3D{
    Vec3 centre;
    float radius;
    std::array<int, 3> color;

    Sphere(const Vec3& _centre, float _radius, std::array<int, 3> _color = {255, 0, 0});

    bool intersect(const Rayon& ray, float& t) const override;
    Vec3 get_normal(const Vec3& point) const override;
};


#endif