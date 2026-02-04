#include "Vector.hpp"
#include <stdexcept>


Vec3::Vec3(float x, float y, float z){
    coords[0] = x;
    coords[1] = y;
    coords[2] = z;
}

Vec3::Vec3(const std::string& s){
    coords = parse_vec(s);
}

void Vec3::print_array() const{
    std::cout << "(" <<coords[0] << ", " << coords[1] << ", " << coords[2] << ")\n";
}

float Vec3::x() const{
    return coords[0];
}

float Vec3::y() const{
    return coords[1];
}

float Vec3::z() const{
    return coords[2];
}

float Vec3::norm() const{

    float val = 0;

    for(int i = 0; i < 3; i++){
        val += pow(coords[i],2);
    }
    return sqrt(val);
}


Vec3 Vec3::normalize() const{
    float k = norm();

    return Vec3(x()/k, y()/k, z()/k);
}

float Vec3::dot(const Vec3& a) const{
    float val = 0.f;
    
    for(int i = 0; i < 3; i++){
        val += coords[i] * a.coords[i];
    } 

    return val;


}

Vec3 Vec3::cross(const Vec3& a) const{

    float val = 0;
    float new_coords[3]; 


    int idx_1 = 0;
    int idx_2 = 0;
    for(int i = 0; i < 3; i++){
        idx_1 = (i+1) % 3;
        idx_2 = (i+2) % 3;
        val = coords[idx_1] * a.coords[idx_2] - coords[idx_2] * a.coords[idx_1];

        new_coords[i] = val;
    }

    return Vec3(new_coords[0], new_coords[1], new_coords[2]); 
}

Vec3 operator+(const Vec3& a, const Vec3& b){
    return Vec3(a.x() + b.x(), a.y() + b.y(), a.z() + b.z());
}
Vec3 operator+(const Vec3& a, const float& k){
    return Vec3(a.x() + k, a.y() + k, a.z() + k);
}
Vec3 operator-(const Vec3& a, const Vec3& b){
    return Vec3(a.x() - b.x(), a.y() - b.y(), a.z() - b.z());
}
Vec3 operator*(const float k, const Vec3& a){
    return Vec3(k * a.x(), k * a.y(),k * a.z());
}

std::array<float, 3> parse_vec(const std::string& s){

    std::array<float, 3> coord_vals;
    int n;
    std::string cur;

    n = 0;

    if(s.size() >= 2 && s[0] == '(' && s[s.length() - 1] == ')'){
        cur = "";
        for(std::size_t i = 1; i < s.length(); i++){
            if(s[i] == ',' || i == s.length() - 1){
                if (n == 3){
                    throw std::runtime_error("Format vecteur invalide " + s + " Trop de valeurs");
                }
                coord_vals[n] = std::stof(cur);
                cur = "";
                n += 1;
                continue;
            }
            cur += s[i];
        }
    }
    else{
        throw std::runtime_error("Format vecteur invalide " + s);
    }
    if (n < 3){
        throw std::runtime_error("Format vecteur invalide " + s + " Trop peu de valeurs");
    }
    return coord_vals; 
}