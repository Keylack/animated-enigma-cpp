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


int main(int argc, char** args){

    //Caméra a les paramètres de la fenêtre
    Camera cam = parse_cam("cam.data"); 

    //Lire data + render scene
    Scene scene = parse_data("scene.data");
    std::vector<Color> image = render(scene, cam);
//    save_ppm("test_data.ppm", image, cam.image_width, cam.image_height);
    
    //création fenêtre + render dedans
    Window window(cam.image_width, cam.image_height);
    
   while(window.poll()){
        window.update(image);
        SDL_Delay(100);
    }


    return 0;
}
