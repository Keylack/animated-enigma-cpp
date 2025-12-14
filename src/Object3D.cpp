#include "Object3D.hpp"
#include <cmath>

//Sphere

Sphere::Sphere(const Vec3& _centre, float _radius, Material _material):
centre(_centre), radius(_radius),  material(_material){}


bool Sphere::intersect(const Rayon& ray, float& t) const{
    Vec3 L = ray.origin - centre;
    float b, c, delta, s1, s2, s;

    b = 2 * (ray.direction.dot(L));
    c = L.dot(L) - pow(radius,2);

    delta = pow(b,2) - 4.f * c;

    if(delta < 0.f){
        return false;
    }
    else if(delta == 0.f && -b/2 > 0.f){
        t = -b/2;
        return true;
    }
    else if(delta > 0.f){
        s1 = std::max(0.f, (-b + sqrtf(delta))/2);
        s2 = std::max(0.f, (-b - sqrtf(delta))/2);

        s = std::min(s1,s2); 
        if(s > 0.f){
            t = s;
            return true;
        }
    }
    return false;
}

Vec3 Sphere::get_normal(const Vec3& point) const{
    return (point - centre).normalize();
}

Color Sphere::get_color() const{
    return material.color;
}

const Material& Sphere::get_material() const{
    return material;
}

//Plane

Plane::Plane(const Vec3& _pt0, const Vec3& _normal, const Material& _material):
            pt0(_pt0), normal(_normal), material(_material) {}


bool Plane::intersect(const Rayon& ray, float& t) const{
    t = std::max(0.f, (normal.dot(pt0 - ray.origin)) / normal.dot(ray.direction));

    if(t > 0){
        return true;
    }
    else{
        return false;
    }
}


Vec3 Plane::get_normal(const Vec3& point) const{
    return normal;
}

Color Plane::get_color() const{
    return material.color;
}

const Material& Plane::get_material() const{
    return material;
}