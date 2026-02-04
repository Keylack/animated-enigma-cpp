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

Cylinder::Cylinder(const Vec3& _centre, const Vec3& _axis, const float& _H, const float& _radius, const Material& _material):
            centre(_centre), axis(_axis), H(_H), radius(_radius), material(_material) {}

bool Cylinder::intersect(const Rayon& ray, float& t) const{
    Vec3 d_perp, o_perp;

    //Composantes de la direction et du centre perpendiculaire à l'axe du cylindre
    d_perp = ray.direction - ray.direction.dot(axis)*axis;

    o_perp = (ray.origin - centre) - ((ray.origin - centre).dot(axis) * axis);

    
    //Résolution de contact sur cylindre infini
    float A, B, C, delta, s1, s2, s;

    A = d_perp.dot(d_perp);
    B = 2 * (d_perp.dot(o_perp));
    C = o_perp.dot(o_perp) - pow(radius,2); 
    
    delta = pow(B,2) - 4 * A * C;

    if(delta < 0.f){
        return false;
    }
    else if(delta == 0.f && -B/(2 * A) > 0.f){
        t = -B/(2 * A);
    }
    else if(delta > 0.f){
        s1 = std::max(0.f, (-B + sqrtf(delta))/(2 * A));
        s2 = std::max(0.f, (-B - sqrtf(delta))/(2 * A));

        s = std::min(s1,s2); 
        if(s > 0.f){
            t = s;
        }
    }
    //si contact avec le cylindre infini, vérifier la hauteur
    
    Vec3 p = ray.origin + t * ray.direction;

    float h_prim = (p - centre).normalize().dot(axis);

//    std::cout << h_prim << std::endl;
    if(h_prim > 0.f && h_prim < H){
        return true;
    } 
    else{
        return false;
    }
}

Vec3 Cylinder::get_normal(const Vec3& point) const{

    float h_prim = (point - centre).normalize().dot(axis);

    if(h_prim > 0 && h_prim < H){
    //Normale flanc cylindre
        Vec3 p_axe = centre + (point - centre).dot(axis) * axis;

        Vec3 res = (point - p_axe).normalize();
//        std::cout << res.x() << " " << res.y() << " " << res.z() << "\n";
        return (point - p_axe).normalize();
    }
    else if (h_prim < 1e-6) {
        //disque inférieur
        return -1 * axis;
    }
    else if (H - h_prim < 1e-6) {
        //disque supérieur
        return axis;
    }

}

Color Cylinder::get_color() const{
    return material.color;
}

const Material& Cylinder::get_material() const{
    return material;
}