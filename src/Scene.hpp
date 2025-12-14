#ifndef SCENE_HPP
#define SCENE_HPP

#include "Object3D.hpp"

struct Light{
    Vec3 position;
    float intensite, k_atten;
    Color color;

    Light(  const Vec3& _position,
            float _intensite = 1.f,
            float _k_atten = 0.f,
            Color _color = Color(1,1,1)) :
            position(_position),
            intensite(_intensite),
            k_atten(_k_atten),
            color(_color) {}

    float distance_pt(const Vec3& pt) const{
        return (pt - position).norm();
    }

    Rayon orientation_ray(Vec3 pt) const{
        Vec3 orientation = (position - pt).normalize();

        return Rayon(pt, orientation);
    }

    float intensite_atten(const Vec3 pt) const{
        float d = distance_pt(pt);

        return intensite * 1 / (1 + k_atten * pow(d, 2));
    } 
};


struct Scene{
    std::vector<Object3D*> objList;
    std::vector<Light> lightSources;

    Scene(std::vector<Object3D*>& _objList, std::vector<Light>& _lightSources);
    
    bool find_closest(const Rayon& ray, Object3D*& obj, float& d) const;
};

#endif