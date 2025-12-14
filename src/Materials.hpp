#ifndef MATERIALS_HPP
#define MATERIALS_HPP
#include "Color.hpp"


struct Material{
    struct Color color, F0;
    float ks, kd;
    int shine;
    bool metallic;

    Material(struct Color _color, float _ks, int _shine, bool _metallic = false, float _kd = 1.f ) : 
    color(_color), ks(_ks), shine(_shine), kd(_kd), metallic(_metallic) {
        if(metallic){
            kd = 0.f;
            F0 = color * (1.f/255.f);
        }
        else{
            F0 = Color(0,0,0);
        }
    } 
    Material();

};

inline const Material PLASTIC_RED {Color(255,50,50), 0.4, 50, false, 0.9};
inline const Material METAL_BLUE {Color(70,90,255), 1.f, 200, true};
inline const Material GROUND_GRAY {Color(100,100,100), 0.f, 1};
inline const Material GOLD {Color(255,181,74), 1.f, 200, true, 1.f};

#endif