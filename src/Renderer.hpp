#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Object3D.hpp"
#include "Scene.hpp"

std::vector<color> render(const Scene& Scene, const Camera& Camera){
    std::vector<struct color> image(Camera.image_width * Camera.image_height);

    float hit_d = 0.f;
    Object3D* hit_obj = nullptr;
    Object3D* dummy = nullptr; 
    Vec3 pt, vecN;
    Rayon shadow_ray;
    float diffuse = 0.f; 
    float hit_light = 0.f;
    int i = 0;
    for (const Rayon& ray : Camera.generate_rayons()){
        if (Scene.find_closest(ray, hit_obj, hit_d)){
            //Point de contact
            pt = Camera.position + hit_d * ray.direction;
            //Vecteur normal à la surface au point de contact
            vecN = hit_obj->get_normal(pt);            

            diffuse = 0.f;

            for(const Light& light : Scene.lightSources){
                //Rayon point contact vers source
                shadow_ray = light.orientation_ray(pt);

                if(!Scene.find_closest(shadow_ray, dummy, hit_light) || hit_light > (light.position - pt).norm()){
                    diffuse += light.intensite_atten(pt) * std::max(0.f, vecN.dot( shadow_ray.direction));
                }
            }
            image[i] = hit_obj->get_color() * diffuse;
        }
        
        i++;
    } 
    return image;
}


#endif