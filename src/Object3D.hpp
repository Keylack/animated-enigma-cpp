#ifndef OBJECT3D_HPP
#define OBJECT3D_HPP

#include "Camera.hpp"
#include "Color.hpp"
#include "Materials.hpp"


struct Object3D{
    virtual bool intersect(const Rayon& ray, float& t) const = 0;
    virtual Vec3 get_normal(const Vec3& point) const = 0;
    virtual Color get_color() const = 0;
    virtual const Material& get_material() const = 0;

    virtual ~Object3D() = default;
};


struct Sphere : public Object3D{
    Vec3 centre;
    float radius;
    const Material material;

    Sphere(const Vec3& _centre, float _radius, Material _material);

    bool intersect(const Rayon& ray, float& t) const override;
    Vec3 get_normal(const Vec3& point) const override;
    Color get_color() const override;
    const Material& get_material() const override;

};

struct Plane : public Object3D{

    Vec3 pt0, normal;
    const Material material;

    Plane(const Vec3& _pt0, const Vec3& _normal, const Material& _material);

    bool intersect(const Rayon& ray, float& t) const override;
    Vec3 get_normal(const Vec3& point) const override;
    Color get_color() const override;
    const Material& get_material() const override;

};


struct Cylinder : public Object3D{
    Vec3 centre, axis;
    float H, radius;
    const Material material;

    Cylinder(const Vec3& _centre, const Vec3& _axis, const float& _H, const float& _radius, const Material& _material);

    bool intersect(const Rayon& ray, float& t) const override;
    Vec3 get_normal(const Vec3& point) const override;
    Color get_color() const override;
    const Material& get_material() const override;

};


#endif