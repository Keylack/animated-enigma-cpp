#include "parseFile.hpp"

std::istream& operator>>(std::istream& is, Vec3& vec){
    std::string s;
    is >> s;
    vec = Vec3(s);
    return is;
}

std::istream& operator>>(std::istream& is, Material& mat){
    std::string s;
    is >> s;
    mat = table.at(s);
    return is;
}

Scene parse_data(const std::string& filename){

    //Listes contenant les objets et lumières
    std::vector<Object3D*> objList = {}; 
    std::vector<Light> lightSources = {}; 

    //Fonction de parse
    std::ifstream file(filename);
    if (!file){
        throw std::runtime_error("Impossible d'ouvrir le fichier !");
    }
    std::string line;

    while (std::getline(file, line)){
        if (line.empty() || line[0] == '#'){
            continue;
        }
        std::istringstream iss(line);
        std::string type;

        iss >> type;

        if (type == "Sphere"){
           Vec3 centre;
           float radius;
           Material mat;
           
           iss >> centre >> radius >> mat;

           objList.push_back(new Sphere(centre, radius, mat));
        }
        else if (type == "Plane"){
            Vec3 pt0;
            Vec3 normal; 
            Material mat;

            iss >> pt0 >> normal >> mat;

            objList.push_back(new Plane(pt0, normal, mat));
        }
        else if(type == "Light"){
            Vec3 centre;

            iss >> centre;
            Light light = Light(centre);
            lightSources.push_back(light);
        }
    }
    Scene scene = Scene(objList, lightSources);

    return scene;
}

Camera parse_cam(const std::string& filename){

    //Listes contenant les objets et lumières
    std::vector<Object3D*> objList = {}; 
    std::vector<Light> lightSources = {}; 

    //Fonction de parse
    std::ifstream file(filename);
    if (!file){
        throw std::runtime_error("Impossible d'ouvrir le fichier !");
    }
    std::string line;

    while (std::getline(file, line)){
        if (line.empty() || line[0] == '#'){
            continue;
        }
        std::istringstream iss(line);

    
        Vec3 orientation; 
        Vec3 position;
        int FOV;
        float aspect_ratio;
        size_t image_width;
        size_t image_height;

        iss >> orientation >> position >> FOV >> aspect_ratio >> image_width >> image_height;

        Camera cam = Camera(orientation, position, FOV, aspect_ratio, image_width, image_height); 
        
        return cam;
    }
}