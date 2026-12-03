#ifndef __VECTORS__
#define __VECTORS__

#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <string>

float randomFloat();
float randomFloatRange(float min, float max);

// MARK: float2
struct float2 {
    float x, y;

    // Constructors
    float2();
    float2(float x_, float y_);

    // Opérateurs membres
    friend std::ostream& operator<<(std::ostream& stream, const float2& obj);
    float2 operator+(const float2& obj) const;
    float2 operator-(const float2& obj) const;
    bool operator==(const float2& obj) const;
    bool operator!=(const float2& obj) const;

    // Méthodes
    float length_sqr() const;
    float length() const;
    float2 perp() const;
};

// Fonctions globales sur float2
float2 perp(const float2& obj);
float2 normalize(const float2& obj);
float dot(const float2& a, const float2& b);

// Opérateurs globaux sur float2
float2 operator*(const float2& v, float s);
float2 operator*(float s, const float2& v);
float2 operator/(const float2& v, float s);

float2 randomFloat2(float xMin, float xMax, float yMin, float yMax);


// MARK: float3
struct float3 {
    float x, y, z;

    // Constructeurs
    float3();
    float3(float a);
    float3(float x_, float y_, float z_);

    // Opérateurs membres
    friend std::ostream& operator<<(std::ostream& stream, const float3& obj);
    float3 operator+(const float3& obj) const;
    float3 operator-() const;
    float3 operator-(const float3& obj) const;
    void operator+=(const float3& obj);
    void operator-=(const float3& obj);
    bool operator==(const float3& obj) const;
    bool operator!=(const float3& obj) const;

    std::string toString() const;

    // Méthodes
    float length_sqr() const;
    float length() const;
};

// Fonctions globales sur float3
float3 normalize(const float3& obj);
float3 cross(const float3& u, const float3& v);
float dot(const float3& a, const float3& b);
float3 perp(const float3 v);


// Opérateurs globaux sur float3
float3 operator*(const float3& v, float s);
float3 operator*(float s, const float3& v);
float3 operator/(const float3& v, float s);

// MARK: float4
struct float4 {
    float x, y, z, w;

    // Constructeurs
    float4();
    float4(float x_, float y_, float z_);
    float4(float x_, float y_, float z_, float w_);

    // Opérateurs membres
    friend std::ostream& operator<<(std::ostream& stream, const float4& obj);
    float4 operator+(const float4& obj) const;
    float4 operator-() const;
    float4 operator-(const float4& obj) const;
    void operator+=(const float4& obj);
    void operator-=(const float4& obj);

    // Méthodes
    float length_sqr() const;
    float length() const;
    void print() const;
};

// Fonctions globales sur float3
float4 normalize(const float4& obj);
float dot(const float4& a, const float4& b);
float4 mul(const float4& u, const float4& v);
float3 to_float3(const float4& v);
float4 to_float4(const float3& v);
float4 to_float4_pos(const float3& v);
float4 to_float4_vec(const float3& v);
float2 to_float2(const float4& v);

// Opérateurs globaux sur float3
float4 operator*(const float4& v, float s);
float4 operator*(float s, const float4& v);
float4 operator/(const float4& v, float s);

std::string formatFloat(float x);

#endif 
