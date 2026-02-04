#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Object3D.hpp"
#include "Scene.hpp"


const int depth_max = 4;
Color trace(const Scene& scene, const Rayon& ray, int depth);


std::vector<Color> render(const Scene& Scene, const Camera& Camera){
    std::vector<struct Color> image(Camera.image_width * Camera.image_height);

    int i = 0;
    Color color;

    for (const Rayon& ray : Camera.generate_rayons()){
        color = trace(Scene, ray, 0);    
        image[i] = color;
        i++;
    } 
    return image;
}

Color trace(const Scene& scene, const Rayon& ray, int depth){

    float hit_d = 0.f;
    Object3D* hit_obj = nullptr;
    Object3D* dummy = nullptr; 
    Vec3 pt, vecN, L, V, H;
    Rayon shadow_ray;
    float diffuse = 0.f; 
    float hit_light = 0.f;
    float specular_brilliance;
    Color current_color;
    const Material* mat;
    float epsilon;

    if(depth > depth_max){
        return Color(0,0,0);
    }

    if (scene.find_closest(ray, hit_obj, hit_d)){
        //Point de contact
        pt = ray.origin + hit_d * ray.direction;
        //Vecteur normal à la surface au point de contact
        vecN = hit_obj->get_normal(pt);            

        V = (-1 * ray.direction).normalize();

//        std::cout << hit_d << std::endl;
        mat = &hit_obj->get_material();

        diffuse = 0.f;
        Color specular_total = Color(0,0,0); 

        Vec3 V = (-1 * ray.direction).normalize();
        float cos_theta = std::max(0.f, vecN.dot(V)); 
        Color reflection_strength = mat->F0 + (Color(1,1,1) - mat->F0) * pow(1 - cos_theta, 5); 
        for(const Light& light : scene.lightSources){
            epsilon = 1e-5; 
            //Rayon point contact vers source
            shadow_ray = light.orientation_ray(pt + epsilon * vecN);

            if(!scene.find_closest(shadow_ray, dummy, hit_light) || hit_light > (light.position - pt).norm()){
                //Calcul diffuse
                diffuse += light.intensite_atten(pt) * std::max(0.f, vecN.dot( shadow_ray.direction));
                //Speculaire Blinn-Phong
                L = shadow_ray.direction;
                H = (L + V).normalize();

                if(depth == 0){
                    specular_brilliance = pow(std::max(0.f, vecN.dot(H)), mat->shine);
                    specular_total = specular_total + reflection_strength * specular_brilliance * light.color * mat->ks; 
                }

            }
        }
        current_color = (Color(1,1,1) - reflection_strength) * mat->color * diffuse * mat->kd + specular_total;

        //Calcul des rayons réfléchis
        epsilon = 1e-3;
        //perfectly reflected ray
        Rayon reflected_ray = Rayon(pt + epsilon * vecN, ray.direction - 2 * (ray.direction.dot(vecN)) * vecN);
        Color reflection_color = trace(scene, reflected_ray, depth + 1);

        //Addition couleurs
        current_color = (Color(1,1,1) - reflection_strength) * current_color + reflection_color * reflection_strength;
        current_color = current_color.clip_color();
        return current_color;    
    }
    else{
        return Color(0,0,0);
    }
}


#endif