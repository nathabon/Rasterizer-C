#ifndef __SCENE__
#define __SCENE__

#include <iostream>
#include <fstream>
#include <array>
#include <string>
#include <vectors.hpp>
#include <matrice.hpp>
#include <raylib.h>
#include <omp.h>


// MARK: Color
struct Color3 {
    int r, g, b;
};

// Multiply a raylib Color by a scalar (free function).
inline Color operator*(const Color& c, const float& t) {
    Color out;
    int r = static_cast<int>(c.r * t);
    int g = static_cast<int>(c.g * t);
    int b = static_cast<int>(c.b * t);
    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;
    out.r = static_cast<unsigned char>(r);
    out.g = static_cast<unsigned char>(g);
    out.b = static_cast<unsigned char>(b);
    out.a = c.a;
    return out;
}

//MARK: Triangle
struct Triangle2 {
    float2 A, B, C;
    Color3 color;

    // Constructeur
    Triangle2();
    Triangle2(float2 A, float2 B, float2 C, Color3 color);

    std::array<float2, 2> getBounds() const;
    float2 getA() const;
    float2 getB() const;
    float2 getC() const;
};

struct Triangle {
    bool hasReference;
    // Vertices
    union {
        float3 A;
        int rA;
    };
    union {
        float3 B;
        int rB;
    };
    union {
        float3 C;
        int rC;
    };

    // UV vertices
    union {
        float2 tA;
        int rtA;
    };
    union {
        float2 tB;
        int rtB;
    };
    union {
        float2 tC;
        int rtC;
    };

    union { // Normal
        float3 n;
        int rn;
    };

    union { // Color
        Color3 color;
        int rcolor;
    };


    // Constructeur
    Triangle();
    Triangle(float3 A, float3 B, float3 C, Color3 color);
    Triangle(float3 A, float3 B, float3 C, float3 n, Color3 color);
    Triangle(float3 A, float3 B, float3 C, float2 tA, float2 tB, float2 tC, float3 n, Color3 color);
    Triangle(int A, int B, int C, int n, int color);

    std::array<float3, 2> getBounds() const;
};

// Fonctions géométriques
inline bool isPointInBounds(float2 P, float2 bMin, float2 bMax);
inline bool isPointRightSide(float2 P, float2 A, float2 B);
inline bool isPointInTriangle(const float2& P, const Triangle2& T);

// MARK: Transformation
class Transformation {
private:
    bool hasChanged;
    bool isCamera;
    mat4 posMatrix, scaleMatrix, rotationMatrix;
    mat4 matrix;

public:
    float3 pos, scale, rotation;
    
    Transformation();
    Transformation(bool _isCamera);
    Transformation(float3 _pos, float3 _scale, float3 _rotation);
    Transformation(float3 _pos, float3 _scale, float3 _rotation, bool _isCamera);

    void forceChanges();
    void setPosition(const float3& p);
    void setScale(const float3& p);
    void setRotation(const float3& p);
    void setCameraMode(bool mode);

    mat4 toMatrix();
};

// MARK: MaterialM
struct MaterialM {
    std::string name; 
    int illum;
    Color color;
    Color* map_kd;
    int texW;
    int texH;
    bool hasTexture;

    MaterialM();
    MaterialM(std::string name, int illum, Color color);
    MaterialM(std::string name, int illum, Image img);
};

//MARK: MeshInfo
class MeshInfo {
private:
    bool hasChanged;
    Transformation transform;
    std::vector<Triangle> worldTriangles;

public:
    std::string name;
    std::vector<Triangle> triangles;
    // mat4 matTransform;
    Texture2D texture;
    Image img;
    Color *pixels;
    int texW = 0;
    int texH = 0;
    bool hasTexture = false;
    std::unordered_map<std::string, MaterialM> materials;

    
    MeshInfo(std::string filename);
    MeshInfo(std::string name, std::vector<Triangle> triangles);
    static MeshInfo loadObj(std::string filename);

    void forceChanges();
    // void updateMatrix();
    void setPosition(const float3& p);
    void setRotation(const float3& p);
    void setScale(const float3& p);
    inline float3 toModelSpace(const float3& v);
    inline float3 toModelSpace(const float4& v);
    Triangle toModelSpace(const Triangle& t);
    std::vector<Triangle> toModelSpace();
};


// MARK: Renderer
class Renderer {
private:
    float ratio, in_width, in_height;
    float half_width, half_height;
    
    bool hasChanged;

    Color* currentTexels = nullptr;
    int currentTexW = 0;
    int currentTexH = 0;
    bool currentHasTex = false;

public:
    int width, height;
    float fov;

    bool backfaceCulling; // TODO: implement
        
    float3 forward, right, up, dir;

    Transformation cameraTransform;
    // mat4 matTransformation;
    std::vector<Color3> imageBuffer;
    std::vector<float> depthBuffer;

    Renderer(int width, int height);
    Renderer(int width, int height, float ratio, float fov);
    Renderer(int width, int height, std::vector<Color3> imageBuffer, std::vector<float> depthBuffer); 

    void writeImage(std::string filename);
    void writeImageDepthBuffer(std::string filename);

    static std::vector<Triangle> loadObj(std::string filename, float3 add);

    void setCameraTransform(Transformation transform);
    void setCameraPos(const float3& p);
    void addCameraPos(const float3& p);
    void setCameraScale(const float3& p);
    void addCameraScale(const float3& p);
    void setCameraRotation(const float3& p);
    void addCameraRotation(const float3& p);

    // void updateMatrix();
    void forceChanges();
    float3 toCameraSpace(const float3& v);
    float4 toCameraSpace(const float4& v);
    Triangle toCameraSpace(const Triangle& T);
    // std::vector<Triangle> toCameraSpace(const MeshInfo& mesh);
    float3 toScreenSpace(const float3& p) const;
    float3 toScreenSpace(const float4& p) const;
    Triangle toScreenSpace(const Triangle& T) const;
    
    void renderTriangle(const Triangle& triangle, bool debug = false, std::vector<Color3>* imgB = nullptr, std::vector<float>* depthB = nullptr);
    // void renderTriangleToBuffers(const Triangle& T, std::vector<Color3>& img, std::vector<float>& depth, bool debug);
    void renderLine(const float3& A, const float3& B, bool debug);
    void renderMesh(MeshInfo& mesh, bool useBuff);
    void renderTriangleLess(const Triangle& triangle);
    void renderAll(const std::vector<Triangle>& triangles);
    void renderAllBuff(const std::vector<Triangle>& triangles);
    void renderAll(std::vector<MeshInfo>& mesh);
    void resetBuffer();
};

// Fonctions de création d'image
void writeImageFile(std::string filename, std::vector<Color3> imageBuffer, int width, int height);
std::vector<Color3> createEmptyColor(int width, int height);
std::vector<float> createEmptyDepthBuffer(int width, int height);
void createTestImage(std::string filename);


Color3 randomColor();

#endif // SCENE_H
