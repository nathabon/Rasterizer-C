#ifndef __MATRICE__
#define __MATRICE__

#include <vectors.h>
#include <iostream>

struct mat4 {
    std::array<float, 16> tab;

    // Constructeurs
    mat4();
    explicit mat4(float a);
    mat4(float2 v, float a, float b);
    mat4(float3 v, float a);

    // Accès
    inline float& operator[](const int& i);
    inline const float& operator[](const int& i) const;
    inline float& operator()(const int& i, const int& j);
    inline const float& operator()(const int& i, const int& j) const;

    // Opérateurs arithmétiques
    mat4 operator+(const mat4& m) const;
    mat4 operator-(const mat4& m) const;
    mat4 operator*(const mat4& m) const;
    float4 operator*(const float4& v) const;

    void print() const;
};

mat4 mat_translation(const float& x, const float& y, const float& z);
mat4 mat_translation(const float3& v);
mat4 mat_scale(const float& x, const float& y, const float& z);
mat4 mat_scale(const float3& v);
mat4 mat_rotation(const float& x, const float& y, const float& z);
mat4 mat_rotation(const float3& v);


#endif