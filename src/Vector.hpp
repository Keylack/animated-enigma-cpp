#ifndef VECTOR_HPP
#define VECTOR_HPP

#include<array>
#include<string>
#include<cmath>
#include<regex>
#include<iostream>

struct Vec3 {
    std::array<float, 3> coords;

    Vec3(float x, float y, float z);
    Vec3(const std::string& s);
    Vec3() = default;

    float x() const;
    float y() const;
    float z() const;

    void print_array() const;
    

    float norm() const;
    Vec3 normalize() const;

    float dot(const Vec3& a) const;
    Vec3 cross(const Vec3& a) const;
};
Vec3 operator+(const Vec3& a, const Vec3& b);
Vec3 operator-(const Vec3& a, const Vec3& b);
Vec3 operator*(const float k, const Vec3& a);

std::array<float, 3> parse_vec(const std::string& s);

#endif