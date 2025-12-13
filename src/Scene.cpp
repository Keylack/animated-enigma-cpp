#include "Scene.hpp"
#include "Object3D.hpp"
#include <cmath>


Scene::Scene(   std::vector<Object3D>& _objList,
                std::vector<Light>& _lightSources):
                objList(_objList),
                lightSources(_lightSources) {}


bool Scene::find_closest(const Rayon& ray, Object3D& obj, float& d){
    
    bool check;
    bool hit = false;
    float d_current = 0.f;

    d = 0.f;

    for(const auto& obj_iter : objList){

        check = obj_iter.intersect(ray, d_current);

        if(check and d_current > 0.f){
            if(d_current < d){
                hit = true;
                obj = obj_iter;
                d = d_current;
            }
        }
    }
    return hit;
}