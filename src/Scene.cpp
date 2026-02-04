#include "Scene.hpp"
#include "Object3D.hpp"


Scene::Scene(   std::vector<Object3D*>& _objList,
                std::vector<Light>& _lightSources):
                objList(_objList),
                lightSources(_lightSources) {}


bool Scene::find_closest(const Rayon& ray, Object3D*& obj, float& d) const{
    
    bool check;
    bool hit = false;
    float d_current = 0.f;

    d = -1.f;
    int i = 0;
    for(const auto obj_iter : objList){
        i++;
        check = obj_iter->intersect(ray, d_current);
        if(check and d_current > 0.f){
            if(d < 0 || d_current < d){
                hit = true;
                obj = obj_iter;
                d = d_current;
            }
        }
    }
    return hit;
}