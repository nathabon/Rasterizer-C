#include "vectors.hpp"
#include <cmath>
#include <iostream>
#include <random>
#include <iomanip>
#include <sstream>
#include <string>

// MARK: float2

// Constructeurs
float2::float2() : x(0.0f), y(0.0f) {}
float2::float2(float x_, float y_) : x(x_), y(y_) {}

// Opérateurs membres
std::ostream& operator<<(std::ostream& stream, const float2& obj) {
    return stream << "float2<" << obj.x << ", " << obj.y << ">";
}

float2 float2::operator+(const float2& obj) const {
    return float2(x + obj.x, y + obj.y);
}

float2 float2::operator-(const float2& obj) const {
    return float2(x - obj.x, y - obj.y);
}

bool float2::operator==(const float2& obj) const {
    return x == obj.x && y == obj.y;
}

bool float2::operator!=(const float2& obj) const {
    return x != obj.x || y != obj.y;
}

// Méthodes
float float2::length_sqr() const {
    return x * x + y * y;
}

float float2::length() const {
    return std::sqrt(length_sqr());
}

float2 float2::perp() const {
    return float2(y, -x);
}

// Fonctions globales sur float2
float2 perp(const float2& obj) {
    return obj.perp();
}

float2 normalize(const float2& obj) {
    return obj / obj.length();
}

float dot(const float2& a, const float2& b) {
    return a.x * b.x + a.y * b.y;
}

// Opérateurs globaux sur float2
float2 operator*(const float2& v, float s) {
    return float2(v.x * s, v.y * s);
}

float2 operator*(float s, const float2& v) {
    return v * s;
}

float2 operator/(const float2& v, float s) {
    return float2(v.x / s, v.y / s);
}

float randomFloat() {
    return (float)(rand()) / (float)(RAND_MAX);
}

float randomFloatRange(float min, float max) {
    return randomFloat() * (max - min) + min;
}

float2 randomFloat2(float xMin, float xMax, float yMin, float yMax) {
    float x = randomFloatRange(xMin, xMax);
    float y = randomFloatRange(yMin, yMax);

    return float2{x, y};
}


// MARK: float3

// Constructeurs
float3::float3() : x(0.0f), y(0.0f), z(0.0f) {}
float3::float3(float a) : x(a), y(a), z(a) {}
float3::float3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

// Opérateurs membres
std::ostream& operator<<(std::ostream& stream, const float3& obj) {
    return stream << "float3<" << obj.x << ", " << obj.y << ", " << obj.z << ">";
}

float3 float3::operator+(const float3& obj) const {
    return float3(x + obj.x, y + obj.y, z + obj.z);
}

float3 float3::operator-() const {
    return float3(-x, -y, -z);
}

float3 float3::operator-(const float3& obj) const {
    return float3(x - obj.x, y - obj.y, z - obj.z);
}

void float3::operator+=(const float3& obj) {
    x += obj.x;
    y += obj.y;
    z += obj.z;
}

void float3::operator-=(const float3& obj) {
    x -= obj.x;
    y -= obj.y;
    z -= obj.z;
}

bool float3::operator==(const float3& obj) const {
    return x == obj.x && y == obj.y && z == obj.z;
}

bool float3::operator!=(const float3& obj) const {
    return x != obj.x || y != obj.y || z != obj.z;
}

std::string float3::toString() const {
    return "float3<" + formatFloat(x) + ", " + formatFloat(y) + ", " + formatFloat(z) + ">";
}


// Méthodes
float float3::length_sqr() const {
    return x * x + y * y + z * z;
}

float float3::length() const {
    return std::sqrt(length_sqr());
}

// Fonctions globales sur float3
float3 normalize(const float3& obj) {
    float l = obj.length();
    return l == 1. ? obj : obj / l;
}

float dot(const float3& a, const float3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

float3 cross(const float3& u, const float3& v) {
    return float3(u.y*v.z - u.z*v.y, u.z*v.x - u.x*v.z, u.x*v.y - u.y*v.x);
}

float3 perp(const float3 v) {
    return float3(v.z, v.y, -v.x);
}

float4 mul(const float4& u, const float4& v) {
    return float4(u.x * v.x, u.y * v.y, u.z * v.z, u.w * v.w);
}

float4 to_float4(const float3& v) {
    return float4(v.x, v.y, v.z, 1.);
}

float3 to_float3(const float4& v) {
    return float3(v.x, v.y, v.z);
}

float4 to_float4_pos(const float3& v) {
    return float4(v.x, v.y, v.z, 1.);
}

float4 to_float4_vec(const float3& v) {
    return float4(v.x, v.y, v.z, 0.);
}

// Opérateurs globaux sur float3
float3 operator*(const float3& v, float s) {
    return float3(v.x * s, v.y * s, v.z * s);
}

float3 operator*(float s, const float3& v) {
    return v * s;
}

float3 operator/(const float3& v, float s) {
    return float3(v.x / s, v.y / s, v.z / s);
}

// MARK: float4

// Constructeurs
float4::float4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
float4::float4(float x_, float y_, float z_) : x(x_), y(y_), z(z_), w(1.f) {}
float4::float4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

// Opérateurs membres
std::ostream& operator<<(std::ostream& stream, const float4& obj) {
    return stream << "float3<" << obj.x << ", " << obj.y << ", " << obj.z << ">";
}

float4 float4::operator+(const float4& obj) const {
    return float4(x + obj.x, y + obj.y, z + obj.z, w + obj.w);
}

float4 float4::operator-() const {
    return float4(-x, -y, -z, w);
}

float4 float4::operator-(const float4& obj) const {
    return float4(x - obj.x, y - obj.y, z - obj.z, w - obj.w);
}

// Méthodes
float float4::length_sqr() const {
    return x * x + y * y + z * z + w * w;
}

float float4::length() const {
    return std::sqrt(length_sqr());
}

// Fonctions globales sur float4
float4 normalize(const float4& obj) {
    return obj / obj.length();
}

float dot(const float4& a, const float4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

float2 to_float2(const float4& v) {
    return float2(v.x, v.y);
}

void float4::print() const {
    std::cout << "|" << formatFloat(x) << "|" << std::endl;
    std::cout << "|" << formatFloat(y) << "|" << std::endl;
    std::cout << "|" << formatFloat(z) << "|" << std::endl;
    std::cout << "|" << formatFloat(w) << "|" << std::endl;
}

// Opérateurs globaux sur float3
float4 operator*(const float4& v, float s) {
    return float4(v.x * s, v.y * s, v.z * s, v.w * s);
}

float4 operator*(float s, const float4& v) {
    return v * s;
}

float4 operator/(const float4& v, float s) {
    return float4(v.x / s, v.y / s, v.z / s, v.w / s);
}


std::string formatFloat(float x) {
    std::ostringstream s;
    std::ostringstream ss;

    int i = (int) x;
    s << i;
    int n = s.str().length();

    ss << std::fixed << std::setprecision(6 - n) << x;
    return ss.str();
}