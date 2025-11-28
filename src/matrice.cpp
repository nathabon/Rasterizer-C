#include "matrice.h"
#include "vectors.h"
#include <iomanip>
#include <math.h>

mat4::mat4() : tab({0.}) {
    tab[0]  = 1.f;
    tab[5]  = 1.f;
    tab[10] = 1.f;
    tab[15] = 1.f;
}

mat4::mat4(float a) : tab({a}) {}

mat4::mat4(float2 v, float a, float b) {
    tab[3] = v.x;
    tab[7] = v.y;
    tab[11] = a;
    tab[15] = b;
}

mat4::mat4(float3 v, float a) {
    tab[3] = v.x;
    tab[7] = v.y;
    tab[11] = v.z;
    tab[15] = a;
}

mat4 mat4::operator+(const mat4& m) const {
    mat4 res;
    for (int i = 0; i < 16; ++i)
        res[i] = tab[i] + m[i];
    return res;
}

mat4 mat4::operator-(const mat4& m) const {
    mat4 res;
    for (int i = 0; i < 16; ++i)
        res[i] = tab[i] - m[i];
    return res;
}

mat4 mat4::operator*(const mat4& m) const {
    mat4 res(0.0f);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += (*this)(i, k) * m(k, j);
            res[i * 4 + j] = sum;
        }
    }
    return res;
}

float4 mat4::operator*(const float4& v) const {
    float4 res;
    res.x = tab[0] * v.x + tab[1] * v.y + tab[2]  * v.z + tab[3]  * v.w;
    res.y = tab[4] * v.x + tab[5] * v.y + tab[6]  * v.z + tab[7]  * v.w;
    res.z = tab[8] * v.x + tab[9] * v.y + tab[10] * v.z + tab[11] * v.w;
    res.w = tab[12]* v.x + tab[13]* v.y + tab[14]* v.z + tab[15]* v.w;
    return res;
}

inline float& mat4::operator[](const int& i) { return tab[i]; }

inline const float& mat4::operator[](const int& i) const { return tab[i]; }

inline float& mat4::operator()(const int& i, const int& j) { return tab[i * 4 + j]; }

inline const float& mat4::operator()(const int& i, const int& j) const { return tab[i * 4 + j]; }

void mat4::print() const {
    std::cout << "|" << formatFloat(tab[0]) << "  " << formatFloat(tab[4]) << "  " << formatFloat(tab[8]) << "  " << formatFloat(tab[12]) << "|" << std::endl;
    std::cout << "|" << formatFloat(tab[1]) << "  " << formatFloat(tab[5]) << "  " << formatFloat(tab[9]) << "  " << formatFloat(tab[13]) << "|" << std::endl;
    std::cout << "|" << formatFloat(tab[2]) << "  " << formatFloat(tab[6]) << "  " << formatFloat(tab[10]) << "  " << formatFloat(tab[14]) << "|" << std::endl;
    std::cout << "|" << formatFloat(tab[3]) << "  " << formatFloat(tab[7]) << "  " << formatFloat(tab[11]) << "  " << formatFloat(tab[15]) << "|" << std::endl;
}

mat4 mat_translation(const float& x, const float& y, const float& z) {
    mat4 m = mat4();
    m(0, 3) = x;
    m(1, 3) = y;
    m(2, 3) = z;

    return m;
}

mat4 mat_translation(const float3& v) {
    return mat_translation(v.x, v.y, v.z);
}

mat4 mat_scale(const float& x, const float& y, const float& z) {
    mat4 m = mat4();
    m(0, 0) = x;
    m(1, 1) = y;
    m(2, 2) = z;

    return m;
}

mat4 mat_scale(const float3& v) {
    return mat_scale(v.x, v.y, v.z);
}

mat4 mat_rotation_y(const float& theta) {
    mat4 m = mat4();
    m(0, 0) = cosf(theta);
    m(0, 2) = sinf(theta);
    m(2, 0) = -sinf(theta);
    m(2, 2) = cosf(theta);

    return m;
}

mat4 mat_rotation_x(const float& theta) {
    mat4 m = mat4();
    m(1, 1) = cosf(theta);
    m(1, 2) = -sinf(theta);
    m(2, 1) = sinf(theta);
    m(2, 2) = cosf(theta);

    return m;
}

mat4 mat_rotation(const float& x, const float& y, const float& z) {
    return mat_rotation_x(x) * mat_rotation_y(y);
}

mat4 mat_rotation(const float3& v) {
    return mat_rotation(v.x, v.y, v.z);
}