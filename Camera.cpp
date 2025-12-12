#include "Camera.hpp"


Camera::Camera( const Vec3& _orientation, 
                const Vec3& _position,
                int _FOV, 
                float _aspect_ratio,
                size_t _image_width,
                size_t _image_height)
    : orientation(_orientation.normalize()),
    position(_position),
    FOV(_FOV),
    aspect_ratio(_aspect_ratio), 
    image_width(_image_width),
    image_height(_image_height),
    d(1.f)
    {}

std::array<float, 2> Camera::get_plan_dim(){
    std::array<float,2> dim;
    //Hauteur
    dim[0] = 2 * tan(FOV / 2 * M_PI / 180);
    //Largeur
    dim[1] = dim[0] * aspect_ratio;
    return dim;
}

Vec3 Camera::get_center_plan(){
    return position + (d * orientation);
}

std::array<Vec3, 2> Camera::plan_axis(){
    //Axes du plan de projection
    std::array<Vec3, 2> axis;

    //up_world arbitraire
    Vec3 up = Vec3(0,1,0);

    //Right
    axis[0] = (up.cross(orientation)).normalize();

    //up
    axis[1] = (axis[0].cross(orientation)).normalize();

    return axis;
}

std::vector<Rayon> Camera::generate_rayons(){
    std::array<float, 2> dim = get_plan_dim();
    
    std::array<Vec3, 2> axis = plan_axis();

    std::vector<Rayon> rayons(image_width * image_height);

    float x1, x2;
    Vec3 pt_origin;

   for(int i = 0; i < image_width; i++){
        for(int j = 0; j < image_height; j++){
            x1 = ((i + 1.f/2) / image_width - 0.5) * dim[1];
            x2 = ((j + 1.f/2) / image_height - 0.5) * dim[0];
            
            pt_origin = get_center_plan() + x1 * axis[0] + x2 * axis[1];

            rayons[i * image_height + j] = Rayon(pt_origin, (pt_origin - position).normalize());
        }
   }
   return rayons;

}




int main(){
   Camera a = Camera(Vec3(0,0,1), Vec3(0,0,0), 90, 1.f, 5, 5);
   
    std::vector<Rayon> rayons = a.generate_rayons();
   
    for(const auto& r: rayons){
         std::cout << "Origin : ";
         r.origin.print_array();
         std::cout << "Direction : ";
         r.direction.print_array();
         std::cout << "\n";
    }
}