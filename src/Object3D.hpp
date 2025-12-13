#ifndef OBJECT3D_HPP
#define OBJECT3D_HPP

#include "Camera.hpp"

struct color{
    std::array<int, 3> rgb; 

    color() : rgb({0,0,0}) {}
    color(int _r, int _g, int _b){
        rgb[0] = _r;
        rgb[1] = _g;
        rgb[2] = _b;
    }
    int r() const{ return rgb[0]; }
    int g() const{ return rgb[1]; }
    int b() const{ return rgb[2]; }
    
    unsigned long create_rgb() const{
        return  ((this->r() & 0xff) << 16) + ((this->g() & 0xff) << 8) + (this->b() & 0xff);
    }

    color operator*(const float& k){
        return color(this->r() * k, this->g() * k, this->b() * k);
    }
};

struct Object3D{
    virtual bool intersect(const Rayon& ray, float& t) const = 0;
    virtual Vec3 get_normal(const Vec3& point) const = 0;
    virtual color get_color() const = 0;

    virtual ~Object3D() = default;
};


struct Sphere : public Object3D{
    Vec3 centre;
    float radius;
    struct color color;

    Sphere(const Vec3& _centre, float _radius, struct color _color);

    bool intersect(const Rayon& ray, float& t) const override;
    Vec3 get_normal(const Vec3& point) const override;
    struct color get_color() const override;
};


#endif