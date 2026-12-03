#ifndef __MATRICE__
#define __MATRICE__

#include <vectors.hpp>
#include <iostream>

struct mat4 {
    std::array<float, 16> tab;

    // Constructors
    mat4();
    explicit mat4(float a);
    mat4(float2 v, float a, float b);
    mat4(float3 v, float a);

    // Factories
    static mat4 identity();
    static mat4 translation(const float& x, const float& y, const float& z);
    static mat4 translation(const float3& v);
    static mat4 rotationX(const float& theta);
    static mat4 rotationY(const float& theta);
    static mat4 rotationZ(const float& theta);
    static mat4 rotation(const float& x, const float& y, const float& z);
    static mat4 rotation(const float3& v);
    static mat4 rotationYXZ(const float& x, const float& y, const float& z);
    static mat4 rotationYXZ(const float3& v);
    static mat4 rotationXYZ(const float& x, const float& y, const float& z);
    static mat4 rotationXYZ(const float3& v);
    static mat4 scale(const float& x, const float& y, const float& z);
    static mat4 scale(const float3& v);

    // TODO: transform inside, not new ?

    // Access
    float& operator[](const int& i);
    const float& operator[](const int& i) const;
    float& operator()(const int& i, const int& j);
    const float& operator()(const int& i, const int& j) const;

    // Maths
    mat4 operator+(const mat4& m) const;
    mat4 operator-() const;
    mat4 operator-(const mat4& m) const;
    mat4 operator*(const mat4& m) const;
    float3 operator*(const float3& v) const;
    float4 operator*(const float4& v) const;

    mat4 transpose() const;

    void print() const;
};


#endif