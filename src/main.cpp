#include "Materials.hpp"
#include "Object3D.hpp"
#include "Renderer.hpp"
#include "parseFile.hpp"
#include "Scene.hpp"
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <fstream>
#include <vector>
#include <chrono>
#include "Window.hpp"

void get_input(Camera& camera);
Vec3 get_value();
void save_ppm();


int main(int argc, char** args){

    //Caméra a les paramètres de la fenêtre
    Camera cam = parse_cam("cam.data"); 

    //Lire data + render scene
    Scene scene = parse_data("scene.data");

    Vec3 direction(-0.1, 0, 0.1);
    scene.lightSources.push_back(Light(cam.position, 2.f, 0.05f));

    Light& light_cam = scene.lightSources.back();

    std::vector<Color> image = render(scene, cam);
//    save_ppm("test_data.ppm", image, cam.image_width, cam.image_height);
    
    //création fenêtre + render dedans
    Window window(cam.image_width, cam.image_height);
    

    while(window.poll()){
        //Contrôle caméra par commande
        get_input(cam); 
        //Vidéo
        /*SDL_Delay(10);
        cam.position = cam.position + direction;
        light_cam.position = cam.position;
        image = render(scene, cam); 
        */
        window.update(image);
    }


    return 0;
}

void save_ppm(const std::string& filename,const std::vector<Color>& image, int width, int height){
    std::ofstream file(filename, std::ios::out);

    if(file.is_open()){
        std::cout << "File " << filename << " opened \n";

        struct Color col;

        file << "P3\n" << width << " " << height << "\n255\n";

        for(int j = 0; j < height; j++){
            for(int i = 0; i < width; i++){
                col = image[j * width + i];
                file << int(col.r()) << " " << int(col.g()) << " " << int(col.b()) << "  ";
            }
            file << "\n";
        }
    }
}

void get_input(Camera& camera){

    std::string s;

    std::cout << "Which camera parameter ? orientation/position" << "\n";
    std::cin >> s;

    Vec3* attr = nullptr;

    if(s == "orientation"){
        attr = &camera.orientation;
    }
    else if (s == "position"){
        attr = &camera.position;
    }
    else{
        std::cout << "Wrong attribute\n";
    }

    *attr = get_value();
}

Vec3 get_value(){
    std::string s;

    std::cout << "Type in value\n";
    std::cin >> s;
    
    return Vec3(s);
}
