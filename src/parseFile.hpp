#ifndef PARSEFILE_HPP
#define PARSEFILE_HPP


#include <sstream>
#include <stdexcept>
#include <string>
#include <fstream>
#include <fstream>
#include "Scene.hpp"
#include "Object3D.hpp"
#include "Materials.hpp"
#include "Vector.hpp"


std::istream& operator>>(std::istream& is, Vec3& vec);

std::istream& operator>>(std::istream& is, Material& mat);

Scene parse_data(const std::string& filename);

Camera parse_cam(const std::string& filename);


#endif 