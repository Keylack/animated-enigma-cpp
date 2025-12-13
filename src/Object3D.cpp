#include "Object3D.hpp"
#include <cmath>


Sphere::Sphere(const Vec3& _centre, float _radius, std::array<int,3> _color):
centre(_centre), radius(_radius), color(_color){}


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


int main(){

    std::cout << "hello, world";

    return 0;
}