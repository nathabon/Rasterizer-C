#include "matrice.hpp"
#include "vectors.hpp"
#include <iomanip>

// MARK: Constructors
mat4::mat4() : tab({0.}) {
    tab[0]  = 1.f;
    tab[5]  = 1.f;
    tab[10] = 1.f;
    tab[15] = 1.f;
}

mat4::mat4(float a) : tab({a}) { }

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

// MARK: Factories

mat4 mat4::identity() {
    mat4 mat = mat4(0.);
    mat[0]  = 1.f;
    mat[5]  = 1.f;
    mat[10] = 1.f;
    mat[15] = 1.f;

    return mat;
}

mat4 mat4::translation(const float& x, const float& y, const float& z) {
    mat4 m = mat4::identity();
    m(0, 3) = x;
    m(1, 3) = y;
    m(2, 3) = z;

    return m;
}

mat4 mat4::translation(const float3& v) {
    return mat4::translation(v.x, v.y, v.z);
}

mat4 mat4::scale(const float& x, const float& y, const float& z) {
    mat4 m = mat4();
    m(0, 0) = x;
    m(1, 1) = y;
    m(2, 2) = z;

    return m;
}

mat4 mat4::scale(const float3& v) {
    return mat4::scale(v.x, v.y, v.z);
}

mat4 mat4::rotationX(const float& theta) {
    mat4 m = mat4();
    m(1, 1) = cosf(theta);
    m(1, 2) = sinf(theta);
    m(2, 1) = -sinf(theta);
    m(2, 2) = cosf(theta);

    return m;
}

mat4 mat4::rotationY(const float& theta) {
    mat4 m = mat4();
    m(0, 0) = cosf(theta);
    m(0, 2) = -sinf(theta);
    m(2, 0) = sinf(theta);
    m(2, 2) = cosf(theta);

    return m;
}

mat4 mat4::rotationZ(const float& theta) {
    mat4 m = mat4();
    m(0, 0) = cosf(theta);
    m(0, 1) = sinf(theta);
    m(1, 0) = -sinf(theta);
    m(1, 1) = cosf(theta);

    return m;
}

mat4 mat4::rotation(const float& x, const float& y, const float& z) {
    return mat4::rotationX(x) * mat4::rotationY(y) * mat4::rotationZ(z);
}

mat4 mat4::rotation(const float3& v) {
    return mat4::rotation(v.x, v.y, v.z);
}

mat4 mat4::rotationXYZ(const float& x, const float& y, const float& z) {
    return mat4::rotationX(x) * mat4::rotationY(y) *  mat4::rotationZ(z);
}

mat4 mat4::rotationXYZ(const float3& v) {
    return mat4::rotationXYZ(v.x, v.y, v.z);
}

mat4 mat4::rotationYXZ(const float& x, const float& y, const float& z) {
    return mat4::rotationY(y) * mat4::rotationX(x) *  mat4::rotationZ(z);
}

mat4 mat4::rotationYXZ(const float3& v) {
    return mat4::rotationYXZ(v.x, v.y, v.z);
}

// MARK: Maths

mat4 mat4::operator+(const mat4& m) const {
    mat4 res;
    for (int i = 0; i < 16; ++i)
        res[i] = tab[i] + m[i];
    return res;
}

mat4 mat4::operator-() const {
    mat4 res;
    for (int i = 0; i < 16; ++i)
        res[i] = -tab[i];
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

float3 mat4::operator*(const float3& v) const {
    float3 res;
    res.x = tab[0] * v.x + tab[1] * v.y + tab[2]  * v.z + tab[3];
    res.y = tab[4] * v.x + tab[5] * v.y + tab[6]  * v.z + tab[7];
    res.z = tab[8] * v.x + tab[9] * v.y + tab[10] * v.z + tab[11];
    return res;
}

float4 mat4::operator*(const float4& v) const {
    float4 res;
    res.x = tab[0]  * v.x + tab[1]  * v.y + tab[2]  * v.z + tab[3]  * v.w;
    res.y = tab[4]  * v.x + tab[5]  * v.y + tab[6]  * v.z + tab[7]  * v.w;
    res.z = tab[8]  * v.x + tab[9]  * v.y + tab[10] * v.z + tab[11] * v.w;
    res.w = tab[12] * v.x + tab[13] * v.y + tab[14] * v.z + tab[15] * v.w;
    return res;
}

float& mat4::operator[](const int& i) { return tab[i]; }

const float& mat4::operator[](const int& i) const { return tab[i]; }

float& mat4::operator()(const int& i, const int& j) { return tab[i * 4 + j]; }

const float& mat4::operator()(const int& i, const int& j) const { return tab[i * 4 + j]; }

mat4 mat4::transpose() const {
    mat4 res;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            res(i, j) = (*this)(j, i);
    return res;
}

void mat4::print() const {
    for (int i = 0; i < 4; ++i) {
        std::cout << "|"
                  << formatFloat((*this)(i, 0)) << "  "
                  << formatFloat((*this)(i, 1)) << "  "
                  << formatFloat((*this)(i, 2)) << "  "
                  << formatFloat((*this)(i, 3))
                  << "|" << '\n';
    }
}
