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
    /*
    // Camera cam = Camera(Vec3(0,0,1), Vec3(0,0,0), 90, 16.f/9.f, 1024, 576);
    Camera cam = Camera(Vec3(0,0,1), Vec3(0,0,0), 90, 1, 1000, 1000);
    // Camera cam = Camera(Vec3(0,0,1));

    Sphere sphere = Sphere(Vec3(-5,3,10), 3.f, PLASTIC_RED);
    Sphere sphere2 = Sphere(Vec3(5,3,10), 3.f, METAL_BLUE);
    //Cylinder cyl = Cylinder(Vec3(0,0,10), Vec3(0,1,0), 10, 1.f, PLASTIC_RED);

    Plane plane = Plane(Vec3(0, -3, 0), Vec3(0,1,0), GROUND_GRAY);

    Light light = Light(Vec3(0,0,8));
    
    std::vector<Object3D*> objList = {&sphere, &sphere2, &plane}; 
    
    std::vector<Light> lightSources = {light}; 
    
    Scene scene = Scene(objList, lightSources);


    auto start = std::chrono::high_resolution_clock::now();

    std::vector<Color> image = render(scene, cam);

    auto end = std::chrono::high_resolution_clock::now();

    auto seconds = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "ms : " <<seconds.count() << "\n";

    save_ppm("test.ppm", image, cam.image_width, cam.image_height);
   */ 
    Camera cam = Camera(Vec3(0,0,1), Vec3(0,0,0), 90, 1, 1000, 1000);
    Scene scene = parse_data("scene.data");
    std::vector<Color> image = render(scene, cam);
    save_ppm("test_data.ppm", image, cam.image_width, cam.image_height);
    
    return 0;

}