#ifndef CAMERA_HPP 
#define CAMERA_HPP

#include "Vector.hpp"
#include <vector>
#include <array>
#include <cmath>

struct Rayon{
    Vec3 origin, direction;

    Rayon() = default;
    Rayon(Vec3 _origin, Vec3 _direction)
    : origin(_origin), direction(_direction) {}
};

struct Camera{
    Vec3 orientation, position;
    int FOV, image_width, image_height;
    float aspect_ratio, d;

    Camera( const Vec3& _orientation,
            const Vec3& _position = Vec3(0,0,0),
            int _FOV = 90,
            float _aspect_ratio = 16.f/9.f,
            size_t _image_width = 1024,
            size_t _image_height = 576);

    std::array<float, 2> get_plan_dim() const;
    Vec3 get_center_plan() const;
    std::array<Vec3, 2> plan_axis() const;
    std::vector<Rayon> generate_rayons() const;   
};


#endif