#ifndef COLOR_HPP 
#define COLOR_HPP

#include <array>
#include <iostream>

struct Color{
    std::array<float, 3> rgb; 

    Color() : rgb({0,0,0}) {}
    Color(float _r, float _g, float _b){
        rgb[0] = _r;
        rgb[1] = _g;
        rgb[2] = _b;
    }
    float r() const{ return rgb[0]; }
    float g() const{ return rgb[1]; }
    float b() const{ return rgb[2]; }
    
    Color clip_color(){
        float _r = std::min(std::max(0.f, r()), 255.f);
        float _g = std::min(std::max(0.f, g()), 255.f);
        float _b = std::min(std::max(0.f, b()), 255.f);

        return Color(_r,_g,_b);
    }
    
    unsigned long create_rgb() const{
        return  ((int(this->r()) & 0xff) << 16) + ((int(this->g()) & 0xff) << 8) + (int(this->b()) & 0xff);
    }
    void print_color() const{
        std::cout << r() << " " << g() << " " << b() << "\n";
    }

    Color operator*(const float& k) const{
        return Color(this->r() * k, this->g() * k, this->b() * k);
    }
    Color operator*(const Color& c) const{
        return Color(this->r() * c.r(), this->g() * c.g(), this->b() * c.b());
    }
    Color operator+(const Color& c) const{
        return Color(this->r() + c.r(), this->g() + c.g(), this->b() + c.b());
    }
    Color operator-(const Color& c) const{
        return Color(this->r() - c.r(), this->g() - c.g(), this->b() - c.b());
    }
};


#endif