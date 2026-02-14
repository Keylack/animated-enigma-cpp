#include "Materials.hpp"
#include "Object3D.hpp"
#include "Renderer.hpp"
#include "parseFile.hpp"
#include "Scene.hpp"
#include <fstream>
#include <vector>
#include <chrono>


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

int main(){
    Camera cam = parse_cam("cam.data"); 
    Scene scene = parse_data("scene.data");
    std::vector<Color> image = render(scene, cam);
    save_ppm("test_data.ppm", image, cam.image_width, cam.image_height);
    
    return 0;
}