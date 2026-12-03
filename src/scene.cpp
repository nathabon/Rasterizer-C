#include "scene.hpp"
#include "matrice.hpp"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>

#define SIZE_ALLOC_THREAD 1024

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std::string item;
    if (s == "\n") return tokens;
    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }

    return tokens;
}

//MARK: Triangle
Triangle2::Triangle2(): A(0., 0.), B(0., 0.), C(0., 0.), color({0, 0, 0}) {}

Triangle2::Triangle2(float2 A, float2 B, float2 C, Color3 color) : A(A), B(B), C(C), color(color) {}

std::array<float2, 2> Triangle2::getBounds() const {
    float minX = std::min({A.x, B.x, C.x});
    float maxX = std::max({A.x, B.x, C.x});
    float minY = std::min({A.y, B.y, C.y});
    float maxY = std::max({A.y, B.y, C.y});
    return { float2{minX, minY}, float2{maxX, maxY} };
}

float2 Triangle2::getA() const {
    float m = A.y;
    float2 a = A;

    if (B.y > m) { m = B.y; a = B; }
    if (C.y > m) { m = C.y; a = C; }

    return a;
}

float2 Triangle2::getB() const {
    float m = B.x;
    float2 b = B;
    float2 gA = getA();

    if (A.x > m && !(A.x == gA.x && A.y == gA.y)) {
        m = A.x;
        b = A;
    }

    if (C.x > m && !(C.x == gA.x && C.y == gA.y)) {
        m = C.x;
        b = C;
    }

    return b;
}

float2 Triangle2::getC() const {
    float2 a = getA();
    float2 b = getB();

    if (A.x == a.x && A.y == a.y) {
        if (B.x == b.x && B.y == b.y) return C;
        return B;
    }

    if (A.x == b.x && A.y == b.y) return C;
    return A;
}

inline bool isPointInBounds(float2 P, float2 bMin, float2 bMax) {
    return bMin.x <= P.x && P.x <= bMax.x &&
           bMin.y <= P.y && P.y <= bMax.y;
}

inline bool isPointRightSide(float2 P, float2 A, float2 B) {
    return (B.x - A.x) * (P.y - A.y) - (B.y - A.y) * (P.x - A.x) >= 0;
}

inline bool isPointInTriangle(const float2& P, const Triangle2& T) {
    bool s1 = isPointRightSide(P, T.A, T.B);
    bool s2 = isPointRightSide(P, T.A, T.C);
    bool s3 = isPointRightSide(P, T.B, T.C);
    return s1 == s2 && s2 == s3;
}

// equality operator for Triangle2 used to detect the "empty"/default triangle
inline bool operator==(const Triangle2& t1, const Triangle2& t2) {
    return t1.A.x == t2.A.x && t1.A.y == t2.A.y &&
           t1.B.x == t2.B.x && t1.B.y == t2.B.y &&
           t1.C.x == t2.C.x && t1.C.y == t2.C.y;
}

inline bool operator==(const Triangle& t1, const Triangle& t2) {
    return t1.A.x == t2.A.x && t1.A.y == t2.A.y && t1.A.z == t2.A.z &&
           t1.B.x == t2.B.x && t1.B.y == t2.B.y && t1.B.z == t2.B.z &&
           t1.C.x == t2.C.x && t1.C.y == t2.C.y && t1.C.z == t2.C.z;
}

Triangle::Triangle(): hasReference(false), A(0., 0., 0.), B(0., 0., 0.), C(0., 0., 0.), n(float3(0., 0., 1.)), color({0, 0, 0}) {}

Triangle::Triangle(float3 A, float3 B, float3 C, Color3 color)
    : hasReference(false), A(A), B(B), C(C), n(float3(0., 0., 1.)), color(color) {}

Triangle::Triangle(float3 A, float3 B, float3 C, float3 n, Color3 color)
    : hasReference(false), A(A), B(B), C(C), n(n), color(color) {}

Triangle::Triangle(int A, int B, int C, int n, int color): hasReference(true), rA(A), rB(B), rC(C), rn(n), rcolor(color) {}
Triangle::Triangle(float3 A, float3 B, float3 C, float2 tA, float2 tB, float2 tC, float3 n, Color3 color) : hasReference(false), A(A), B(B), C(C), tA(tA), tB(tB), tC(tC), n(n), color(color) {}


std::array<float3, 2> Triangle::getBounds() const {
    float minX = std::min({A.x, B.x, C.x});
    float maxX = std::max({A.x, B.x, C.x});
    float minY = std::min({A.y, B.y, C.y});
    float maxY = std::max({A.y, B.y, C.y});
    float minZ = std::min({A.z, B.z, C.z});
    float maxZ = std::max({A.z, B.z, C.z});
    return { float3{minX, minY, minZ}, float3{maxX, maxY, maxZ} };
}

inline int sign(float n) {
    return (n == 0.) ? 0 : ((n > 0.) ? 1 : -1);
}

inline int clamp(int n, int a, int b) {
    if (n < a) return a;
    if (n > b) return b;
    return n;
}

//MARK: Image

void writeImageFile(std::string filename, std::vector<Color3> imageBuffer, int width, int height) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << " !" << std::endl;
        return;
    }

    file << "P3\n";
    file << width << " " << height << "\n";
    file << "255\n"; // plage de couleur

    for (int i = 0; i < height * width; i++) {
        const Color3& c = imageBuffer[i];
        file << c.r << " " << c.g << " " << c.b << "\n";
    }

    file.close();
}

void writeImageFileBuffer(std::string filename, std::vector<float> depthBuffer, int width, int height) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << " !" << std::endl;
        return;
    }

    file << "P3\n";
    file << width << " " << height << "\n";
    file << "255\n"; // plage de couleur

    float m = INFINITY;
    if (!depthBuffer.empty()) {
        m = *std::min_element(depthBuffer.begin(), depthBuffer.end());
    }
    m = sqrtf(m);

    for (int i = 0; i < height * width; i++) {
        float _f = sqrtf(depthBuffer[i]) / (int)m * 100;
        if (!isfinite(_f)) {
            file << "0 0 0\n";
        } else {
            int f = 255 - clamp((int)_f, 0, 255);
            std::cout << f << "\n";
            std::cout << _f << "\n";
            file << f << " " << f << " "<< f << "\n";
        }
        
    }

    file.close();
}


// MARK: Transformation
Transformation::Transformation() : 
    hasChanged(false), isCamera(false),
    posMatrix(mat4::identity()), scaleMatrix(mat4::identity()), rotationMatrix(mat4::identity()),
    pos(float3()), scale(float3(1.)), rotation(float3()) { }

Transformation::Transformation(bool _isCamera) : 
    hasChanged(false), isCamera(_isCamera),
    posMatrix(mat4::identity()), scaleMatrix(mat4::identity()), rotationMatrix(mat4::identity()),
    pos(float3()), scale(float3(1.)), rotation(float3()) { }

Transformation::Transformation(float3 _pos, float3 _scale, float3 _rotation) : 
    hasChanged(false), isCamera(false),
    posMatrix(mat4::translation(_pos)), scaleMatrix(mat4::scale(_scale)), rotationMatrix(mat4::rotation(_rotation)),
    pos(_pos), scale(_scale), rotation(_rotation) { }

Transformation::Transformation(float3 _pos, float3 _scale, float3 _rotation, bool _isCamera) : 
    hasChanged(false), isCamera(_isCamera),
    posMatrix(mat4::translation(_pos)), scaleMatrix(mat4::scale(_scale)), rotationMatrix(mat4::rotation(_rotation)),
    pos(_pos), scale(_scale), rotation(_rotation) { }


void Transformation::forceChanges() {
    hasChanged = true;
}

void Transformation::setPosition(const float3& p) {
    if (p == pos) return ;
    hasChanged = true;
    pos = p;
    posMatrix = mat4::translation(isCamera ? -pos : pos);
}

void Transformation::setScale(const float3& p) {
    if (p == scale) return ;
    hasChanged = true;
    scale = p;
    scaleMatrix = mat4::scale(scale);
    scaleMatrix.print();
}

void Transformation::setRotation(const float3& p) {
    if (p == rotation) return ;
    hasChanged = true;
    rotation = p;
    rotationMatrix = isCamera ? mat4::rotationYXZ(rotation) : mat4::rotation(rotation);
}

mat4 Transformation::toMatrix() {
    if (!hasChanged) return matrix;
    hasChanged = false;
    if (isCamera) {
        matrix = rotationMatrix.transpose() * posMatrix;
    } else {
        matrix = posMatrix * rotationMatrix * scaleMatrix;
        printf("pos\n");
        posMatrix.print();
        printf("rot\n");
        rotationMatrix.print();
        printf("scale\n");
        scaleMatrix.print();
        std::cout << "Matrix whole" << std::endl;
        matrix.print();
    }
    
    return matrix;
}



MaterialM::MaterialM() : 
    name(""), illum(0), color(BLACK), map_kd(NULL), texH(0), texW(0), hasTexture(false) {}
MaterialM::MaterialM(std::string name, int illum, Color color) : name(name), illum(illum), color(color), map_kd(NULL), texH(0), texW(0), hasTexture(false) {}
MaterialM::MaterialM(std::string name, int illum, Image img) : name(name), illum(illum), color(BLACK), map_kd(LoadImageColors(img)), texH(img.height), texW(img.width), hasTexture(true) {}

//MARK: MeshInfo
MeshInfo::MeshInfo(std::string filename) {
    *this = MeshInfo::loadObj(filename);
    hasChanged = true;
    transform = Transformation();
}

MeshInfo::MeshInfo(std::string name, std::vector<Triangle> triangles) 
    : name(name), triangles(triangles), hasChanged(false){}

MeshInfo MeshInfo::loadObj(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open OBJ file: " << filename << "\n";
        std::invalid_argument("file nout found");
    }

    std::string name = "mesh";
    std::vector<float3> V;   // vertices
    std::vector<float3> VN;  // normals
    std::vector<float2> VT;  // texcoords
    std::vector<Triangle> triangles;

    auto toZero = [](int i, int total) {
        return i > 0 ? i - 1 : total + i;
    };

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        auto parts = split(line, ' ');
        if (parts.empty()) continue;

        if (parts[0] == "o" && parts.size() >= 2) {
            name = parts[1];
        }
        else if (parts[0] == "v" && parts.size() >= 4) {
            V.emplace_back(std::stof(parts[1]), std::stof(parts[2]), std::stof(parts[3]));
        }
        else if (parts[0] == "vt" && parts.size() >= 3) {
            VT.emplace_back(std::stof(parts[1]), 1.0f - std::stof(parts[2]));  // flip Y
        }
        else if (parts[0] == "vn" && parts.size() >= 4) {
            VN.emplace_back(std::stof(parts[1]), std::stof(parts[2]), std::stof(parts[3]));
        }
        else if (parts[0] == "f" && parts.size() >= 4) {

            struct IDX { int v, t, n; };
            std::vector<IDX> idx;

            for (size_t i = 1; i < parts.size(); i++) {
                auto comp = split(parts[i], '/');
                IDX id{0,0,0};

                if (comp.size() >= 1 && !comp[0].empty())
                    id.v = std::stoi(comp[0]);
                if (comp.size() >= 2 && !comp[1].empty())
                    id.t = std::stoi(comp[1]);
                if (comp.size() >= 3 && !comp[2].empty())
                    id.n = std::stoi(comp[2]);

                idx.push_back(id);
            }

            // triangulation en éventail
            for (int k = 1; k + 1 < (int)idx.size(); k++) {

                auto triIdx = [&](IDX id) {
                    int iv = toZero(id.v, V.size());
                    int it = id.t ? toZero(id.t, VT.size()) : -1;
                    int in = id.n ? toZero(id.n, VN.size()) : -1;

                    return std::tuple<float3, float2, float3>(
                        V[iv],
                        it >= 0 ? VT[it] : float2(0,0),
                        in >= 0 ? VN[in] : float3(0,0,0)
                    );
                };

                auto [A, UV_A, NA] = triIdx(idx[0]);
                auto [B, UV_B, NB] = triIdx(idx[k]);
                auto [C, UV_C, NC] = triIdx(idx[k+1]);

                float3 normal;
                if (NA.length() > 0 && NB.length() > 0 && NC.length() > 0)
                    normal = normalize((NA + NB + NC) / 3.0f);
                else
                    normal = normalize(cross(B - A, C - A));
                triangles.push_back({
                    A, B, C,
                    UV_A, UV_B, UV_C,
                    normal,
                    randomColor()
                });
            }
        }
    }

    file.close();
    return MeshInfo(name, triangles);
}

//MARK: loadMTL
std::unordered_map<std::string, MaterialM> loadMtl(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open mtl file: " << filename << "\n";
        std::invalid_argument("file nout found");
    }

    std::unordered_map<std::string, MaterialM> materials;
    MaterialM current;
    std::vector<float3> VN;  // normals
    std::vector<float2> VT;  // texcoords
    std::vector<Triangle> triangles;

    auto toZero = [](int i, int total) {
        return i > 0 ? i - 1 : total + i;
    };

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        auto parts = split(line, ' ');

        if (parts[0] == "#") continue;
        else if (parts[0] == "newmtl") {
            if (current.name != "") materials[current.name] = current;
            current = MaterialM();
            current.name = parts[1];
        } else if (parts[0] == "Kd") {
            float r, g, b;
            r = std::stof(parts[1]);
            g = std::stof(parts[2]);
            b = std::stof(parts[3]);
            current.color = {(unsigned char)(int)(r * 255.), (unsigned char)(int)(g * 255.), (unsigned char)(int)(b * 255.)};
        } else if (parts[0] == "map_Ka" || parts[0] == "map_Kd") {
            Image img = LoadImage(parts[1].c_str());
            current.map_kd = LoadImageColors(img);
            current.texH = img.height;
            current.texW = img.width;
            current.hasTexture = true;
        }
    }
    file.close();

    return materials;
}

// MARK: Mesh transformations
void MeshInfo::forceChanges() {
    transform.forceChanges();
}

// void MeshInfo::updateMatrix() {
//     matTransform = mat4::translation(transform.pos) * mat4::rotation(transform.rotation) * mat4::scale(transform.scale);
// }

void MeshInfo::setPosition(const float3& pos) {
    transform.setPosition(pos);
    hasChanged = true;
}

void MeshInfo::setRotation(const float3& rotation) {
    transform.setRotation(rotation);
    hasChanged = true;
}

void MeshInfo::setScale(const float3& scale) {
    transform.setScale(scale);
    hasChanged = true;
}

inline float3 MeshInfo::toModelSpace(const float3& v)  {
    return transform.toMatrix() * v;
}

inline float3 MeshInfo::toModelSpace(const float4& v)  {
    return to_float3(transform.toMatrix() * v);
}

Triangle MeshInfo::toModelSpace(const Triangle& t) {
    float3 A = toModelSpace(to_float4(t.A));
    float3 B = toModelSpace(to_float4(t.B));
    float3 C = toModelSpace(to_float4(t.C));
    float3 n = toModelSpace(to_float4_vec(t.n));
    return Triangle(A, B, C, t.tA, t.tB, t.tC, n, t.color);
}

std::vector<Triangle> MeshInfo::toModelSpace() {
    if (!hasChanged) return worldTriangles;
    std::vector<Triangle> res;
    for (const Triangle& t : triangles) {
        res.push_back(toModelSpace(t));
    }
    worldTriangles = res;
    hasChanged = false;

    return res;
}

//MARK: Scene
Renderer::Renderer(int width, int height): width(width), height(height), fov(fov), ratio(ratio), imageBuffer(createEmptyColor(width, height)), depthBuffer(createEmptyDepthBuffer(width, height)) {
    // in_height = 2 * tanf(fov / 2.) * height;
    // in_width = ratio * in_height;
    half_height = height / 2.;
    half_width = width / 2.;

    cameraTransform = Transformation(true);
    forward = float3(0., 0., 1.);
    right = float3(1., 0., 0.);
    up = float3(0., 1., 0.);
    dir = float3(0., 0., 1.);
}

void Renderer::writeImage(std::string filename) {
    writeImageFile(filename, imageBuffer, width, height);
}

void Renderer::writeImageDepthBuffer(std::string filename) {
    writeImageFileBuffer(filename, depthBuffer, width, height);
}

void Renderer::setCameraTransform(Transformation transform) {
    transform = transform;
    hasChanged = true;
}

void Renderer::setCameraPos(const float3& p) {
    if (p == cameraTransform.pos) return;
    cameraTransform.setPosition(p);
    hasChanged = true;
}

void Renderer::addCameraPos(const float3& p) {
    // TODO: change to better in Transformation
    cameraTransform.setPosition(cameraTransform.pos + p);
    hasChanged = true;
}

void Renderer::setCameraScale(const float3& p) {
    if (p == cameraTransform.scale) return;
    cameraTransform.setScale(p);
    hasChanged = true;
}

void Renderer::addCameraScale(const float3& p) {
    // TODO: optimize
    cameraTransform.setScale(cameraTransform.scale + p);
    hasChanged = true;
}

void Renderer::setCameraRotation(const float3& p) {
    if (p == cameraTransform.rotation) return;
    // std::cout << "Setting camera rotation, from " << cameraTransform.rotation << " to " << p << std::endl;
    cameraTransform.setRotation(p);
    hasChanged = true;
    float cp = cosf(p.x);
    forward = float3(-sinf(p.y) * cp, sinf(p.x), cosf(p.y) * cp);
    right = float3(cosf(p.y), 0., sinf(p.y));
} 


void Renderer::forceChanges() {
    cameraTransform.forceChanges();
    hasChanged = true;
}

float3 Renderer::toCameraSpace(const float3& v) {
    return cameraTransform.toMatrix() * v;
}

float4 Renderer::toCameraSpace(const float4& v) {
    return cameraTransform.toMatrix() * v;
}

Triangle Renderer::toCameraSpace(const Triangle& T) {
    float3 A = to_float3(toCameraSpace(to_float4_pos(T.A)));
    float3 B = to_float3(toCameraSpace(to_float4_pos(T.B)));
    float3 C = to_float3(toCameraSpace(to_float4_pos(T.C)));
    float3 n = to_float3(toCameraSpace(to_float4_vec(T.n)));

    return Triangle(A, B, C, T.tA, T.tB, T.tC, n, T.color);
}

// std::vector<Triangle> Renderer::toCameraSpace(const MeshInfo& mesh) {
//     std::vector<Triangle> res;
//     for (const Triangle& t: mesh.triangles) {
//         res.push_back(toCameraSpace(mesh.toModelSpace(t)));
//     }

//     return res;
// }

float3 Renderer::toScreenSpace(const float3& p) const {
    // if (p.z < 0.1f) return {INFINITY, INFINITY, INFINITY};
    return float3(p.x / p.z * half_width + half_width, -p.y / p.z * half_height + half_height, p.z);
}

float3 Renderer::toScreenSpace(const float4& p) const {
    // if (p.z == 0.01f) return {INFINITY, INFINITY, INFINITY};
    return float3(p.x / p.z * half_width + half_width, -p.y / p.z * half_height + half_height, p.z);
}


Triangle Renderer::toScreenSpace(const Triangle& T) const {
    float3 a = toScreenSpace(T.A);
    float3 b = toScreenSpace(T.B);
    float3 c = toScreenSpace(T.C);
    // if (!std::isfinite(a.x) || !std::isfinite(b.x) || !std::isfinite(c.x)) return Triangle();

    return Triangle(a, b, c, T.tA, T.tB, T.tC, T.n, T.color);
}


//MARK: renderTriangle
void Renderer::renderTriangle(const Triangle& T, bool debug, std::vector<Color3>* imgB, std::vector<float>* depthB) {
    if (T == Triangle()) return;

    const bool toBuffers = (imgB && depthB);
    std::vector<Color3>& img = toBuffers ? *imgB : imageBuffer;
    std::vector<float>& depth = toBuffers ? *depthB : depthBuffer;

    // Sommets écran : x,y projetés, z profondeur cam, 1/z pour perspective-correct
    struct V2 {
        float x, y, z;
        float invZ;
        float uInvZ, vInvZ; // uv * invZ
    };

    // initialiser vertices + uv*invZ
    float invz0 = 1.0f / T.A.z;
    float invz1 = 1.0f / T.B.z;
    float invz2 = 1.0f / T.C.z;

    V2 v0 = { T.A.x, T.A.y, T.A.z, invz0, T.tA.x * invz0, T.tA.y * invz0 };
    V2 v1 = { T.B.x, T.B.y, T.B.z, invz1, T.tB.x * invz1, T.tB.y * invz1 };
    V2 v2 = { T.C.x, T.C.y, T.C.z, invz2, T.tC.x * invz2, T.tC.y * invz2 };

    // sort by Y then X
    auto sortByYThenX = [](V2& a, V2& b) {
        if (a.y > b.y || (a.y == b.y && a.x > b.x)) std::swap(a, b);
    };
    sortByYThenX(v0, v1);
    sortByYThenX(v0, v2);
    sortByYThenX(v1, v2);

    float area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y);
    if (fabsf(area) < 1e-6f) return;

    auto edgeT = [](const V2& a, const V2& b, float y) {
        float dy = b.y - a.y;
        if (fabsf(dy) < 1e-6f) return 0.0f;
        float t = (y - a.y) / dy;
        return std::clamp(t, 0.0f, 1.0f);
    };

    auto interp = [](float a, float b, float t) { return a + t * (b - a); };

    int minY = std::max(0, (int)std::floor(v0.y));
    int maxY = std::min(height - 1, (int)std::ceil(v2.y));
    int midY = std::min(maxY, (int)std::ceil(v1.y));
    midY = clamp(midY, 0, height);

    // scanlines : up
    for (int y = minY; y < midY; ++y) {
        float fy = (float)y + 0.5f;
        float tA = edgeT(v0, v2, fy);
        float tB = edgeT(v0, v1, fy);

        float x1 = interp(v0.x, v2.x, tA);
        float x2 = interp(v0.x, v1.x, tB);

        float invZ1 = interp(v0.invZ, v2.invZ, tA);
        float invZ2 = interp(v0.invZ, v1.invZ, tB);

        float uInvZ1 = interp(v0.uInvZ, v2.uInvZ, tA);
        float uInvZ2 = interp(v0.uInvZ, v1.uInvZ, tB);

        float vInvZ1 = interp(v0.vInvZ, v2.vInvZ, tA);
        float vInvZ2 = interp(v0.vInvZ, v1.vInvZ, tB);

        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(invZ1, invZ2);
            std::swap(uInvZ1, uInvZ2);
            std::swap(vInvZ1, vInvZ2);
        }

        int minX = std::max(0, (int)std::floor(x1));
        int maxX = std::min(width - 1, (int)std::ceil(x2));
        if (maxX < minX) continue;
        float dx = x2 - x1;
        if (fabsf(dx) < 1e-6f) continue;

        for (int x = minX; x <= maxX; ++x) {
            float fx = (float)x + 0.5f;
            float t = (fx - x1) / dx;
            t = std::clamp(t, 0.0f, 1.0f);

            float invZ = interp(invZ1, invZ2, t);
            if (invZ <= 0.0f) continue;

            // perspective-correct UV
            float uInvZ = interp(uInvZ1, uInvZ2, t);
            float vInvZ = interp(vInvZ1, vInvZ2, t);
            float u = uInvZ / invZ;
            float v = vInvZ / invZ;

            // sample texture if available
            Color3 finalColor = T.color;
            if (currentHasTex && currentTexels) {
                int texX = (int)std::floor(u * (currentTexW - 1));
                int texY = (int)std::floor(v * (currentTexH - 1));
                texX = std::clamp(texX, 0, currentTexW - 1);
                texY = std::clamp(texY, 0, currentTexH - 1);
                Color c = currentTexels[ texY * currentTexW + texX ];
                finalColor = Color3{ c.r, c.g, c.b };
            }

            float z = 1.0f / invZ;
            int idx = y * width + x;
            if (z < depth[idx]) {
                depth[idx] = z;
                img[idx] = finalColor;
            }
        }
    }

    // scanlines : bas
    for (int y = midY; y <= maxY; ++y) {
        float fy = (float)y + 0.5f;
        float tA = edgeT(v0, v2, fy);
        float tB = edgeT(v1, v2, fy);

        float x1 = interp(v0.x, v2.x, tA);
        float x2 = interp(v1.x, v2.x, tB);

        float invZ1 = interp(v0.invZ, v2.invZ, tA);
        float invZ2 = interp(v1.invZ, v2.invZ, tB);

        float uInvZ1 = interp(v0.uInvZ, v2.uInvZ, tA);
        float uInvZ2 = interp(v1.uInvZ, v2.uInvZ, tB);

        float vInvZ1 = interp(v0.vInvZ, v2.vInvZ, tA);
        float vInvZ2 = interp(v1.vInvZ, v2.vInvZ, tB);

        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(invZ1, invZ2);
            std::swap(uInvZ1, uInvZ2);
            std::swap(vInvZ1, vInvZ2);
        }

        int minX = std::max(0, (int)std::floor(x1));
        int maxX = std::min(width - 1, (int)std::ceil(x2));
        if (maxX < minX) continue;
        float dx = x2 - x1;
        if (fabsf(dx) < 1e-6f) continue;

        for (int x = minX; x <= maxX; ++x) {
            float fx = (float)x + 0.5f;
            float t = (fx - x1) / dx;
            t = std::clamp(t, 0.0f, 1.0f);

            float invZ = interp(invZ1, invZ2, t);
            if (invZ <= 0.0f) continue;

            float uInvZ = interp(uInvZ1, uInvZ2, t);
            float vInvZ = interp(vInvZ1, vInvZ2, t);
            float u = uInvZ / invZ;
            float v = vInvZ / invZ;

            Color3 finalColor = T.color;
            if (currentHasTex && currentTexels) {
                int texX = (int)std::floor(u * (currentTexW - 1));
                int texY = (int)std::floor(v * (currentTexH - 1));
                texX = std::clamp(texX, 0, currentTexW - 1);
                texY = std::clamp(texY, 0, currentTexH - 1);
                Color c = currentTexels[ texY * currentTexW + texX ];
                finalColor = Color3{ c.r, c.g, c.b };
            }

            float z = 1.0f / invZ;
            int idx = y * width + x;
            if (z < depth[idx]) {
                depth[idx] = z;
                img[idx] = finalColor;
            }
        }
    }
}


// void renderTriangleToBuffers(const Triangle& T, std::vector<Color3>& img, std::vector<float>& depth, bool debug) {
//     // TODO: use the above function and just change the outcome
//     if (T == Triangle()) return;

//     struct V2 {
//         float x, y, z;
//         float invZ;
//         float uInvZ, vInvZ; // uv * invZ
//     };

//     float invz0 = 1.0f / T.A.z;
//     float invz1 = 1.0f / T.B.z;
//     float invz2 = 1.0f / T.C.z;

//     V2 v0 = { T.A.x, T.A.y, T.A.z, invz0, T.tA.x * invz0, T.tA.y * invz0 };
//     V2 v1 = { T.B.x, T.B.y, T.B.z, invz1, T.tB.x * invz1, T.tB.y * invz1 };
//     V2 v2 = { T.C.x, T.C.y, T.C.z, invz2, T.tC.x * invz2, T.tC.y * invz2 };

//     auto sortByYThenX = [](V2& a, V2& b) {
//         if (a.y > b.y || (a.y == b.y && a.x > b.x)) std::swap(a, b);
//     };
//     sortByYThenX(v0, v1);
//     sortByYThenX(v0, v2);
//     sortByYThenX(v1, v2);

//     float area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y);
//     if (fabsf(area) < 1e-6f) return;

//     auto edgeT = [](const V2& a, const V2& b, float y) {
//         float dy = b.y - a.y;
//         if (fabsf(dy) < 1e-6f) return 0.0f;
//         float t = (y - a.y) / dy;
//         return std::clamp(t, 0.0f, 1.0f);
//     };

//     auto interp = [](float a, float b, float t) { return a + t * (b - a); };

//     int minY = std::max(0, (int)std::floor(v0.y));
//     int maxY = std::min(height - 1, (int)std::ceil(v2.y));
//     int midY = std::min(maxY, (int)std::ceil(v1.y));
//     midY = clamp(midY, 0, height);

//     // --- scanlines haut/bas : même code, mais on écrit dans img/depth ---

//     // Partie haute
//     for (int y = minY; y < midY; ++y) {
//         float fy = (float)y + 0.5f;
//         float tA = edgeT(v0, v2, fy);
//         float tB = edgeT(v0, v1, fy);

//         float x1 = interp(v0.x, v2.x, tA);
//         float x2 = interp(v0.x, v1.x, tB);

//         float invZ1 = interp(v0.invZ, v2.invZ, tA);
//         float invZ2 = interp(v0.invZ, v1.invZ, tB);

//         float uInvZ1 = interp(v0.uInvZ, v2.uInvZ, tA);
//         float uInvZ2 = interp(v0.uInvZ, v1.uInvZ, tB);

//         float vInvZ1 = interp(v0.vInvZ, v2.vInvZ, tA);
//         float vInvZ2 = interp(v0.vInvZ, v1.vInvZ, tB);

//         if (x1 > x2) {
//             std::swap(x1, x2);
//             std::swap(invZ1, invZ2);
//             std::swap(uInvZ1, uInvZ2);
//             std::swap(vInvZ1, vInvZ2);
//         }

//         int minX = std::max(0, (int)std::floor(x1));
//         int maxX = std::min(width - 1, (int)std::ceil(x2));
//         if (maxX < minX) continue;
//         float dx = x2 - x1;
//         if (fabsf(dx) < 1e-6f) continue;

//         for (int x = minX; x <= maxX; ++x) {
//             float fx = (float)x + 0.5f;
//             float t = (fx - x1) / dx;
//             t = std::clamp(t, 0.0f, 1.0f);

//             float invZ = interp(invZ1, invZ2, t);
//             if (invZ <= 0.0f) continue;

//             float uInvZ = interp(uInvZ1, uInvZ2, t);
//             float vInvZ = interp(vInvZ1, vInvZ2, t);
//             float u = uInvZ / invZ;
//             float v = vInvZ / invZ;

//             Color3 finalColor = T.color;
//             if (currentHasTex && currentTexels) {
//                 int texX = (int)std::floor(u * (currentTexW - 1));
//                 int texY = (int)std::floor(v * (currentTexH - 1));
//                 texX = std::clamp(texX, 0, currentTexW - 1);
//                 texY = std::clamp(texY, 0, currentTexH - 1);
//                 Color c = currentTexels[ texY * currentTexW + texX ];
//                 finalColor = Color3{ c.r, c.g, c.b };
//             }

//             float z = 1.0f / invZ;
//             int idx = y * width + x;

//             if (z < depth[idx]) {
//                 depth[idx] = z;
//                 img[idx] = finalColor;
//             }
//         }
//     }

//     // Partie basse
//     for (int y = midY; y <= maxY; ++y) {
//         float fy = (float)y + 0.5f;
//         float tA = edgeT(v0, v2, fy);
//         float tB = edgeT(v1, v2, fy);

//         float x1 = interp(v0.x, v2.x, tA);
//         float x2 = interp(v1.x, v2.x, tB);

//         float invZ1 = interp(v0.invZ, v2.invZ, tA);
//         float invZ2 = interp(v1.invZ, v2.invZ, tB);

//         float uInvZ1 = interp(v0.uInvZ, v2.uInvZ, tA);
//         float uInvZ2 = interp(v1.uInvZ, v2.uInvZ, tB);

//         float vInvZ1 = interp(v0.vInvZ, v2.vInvZ, tA);
//         float vInvZ2 = interp(v1.vInvZ, v2.vInvZ, tB);

//         if (x1 > x2) {
//             std::swap(x1, x2);
//             std::swap(invZ1, invZ2);
//             std::swap(uInvZ1, uInvZ2);
//             std::swap(vInvZ1, vInvZ2);
//         }

//         int minX = std::max(0, (int)std::floor(x1));
//         int maxX = std::min(width - 1, (int)std::ceil(x2));
//         if (maxX < minX) continue;
//         float dx = x2 - x1;
//         if (fabsf(dx) < 1e-6f) continue;

//         for (int x = minX; x <= maxX; ++x) {
//             float fx = (float)x + 0.5f;
//             float t = (fx - x1) / dx;
//             t = std::clamp(t, 0.0f, 1.0f);

//             float invZ = interp(invZ1, invZ2, t);
//             if (invZ <= 0.0f) continue;

//             float uInvZ = interp(uInvZ1, uInvZ2, t);
//             float vInvZ = interp(vInvZ1, vInvZ2, t);
//             float u = uInvZ / invZ;
//             float v = vInvZ / invZ;

//             Color3 finalColor = T.color;
//             if (currentHasTex && currentTexels) {
//                 int texX = (int)std::floor(u * (currentTexW - 1));
//                 int texY = (int)std::floor(v * (currentTexH - 1));
//                 texX = std::clamp(texX, 0, currentTexW - 1);
//                 texY = std::clamp(texY, 0, currentTexH - 1);
//                 Color c = currentTexels[ texY * currentTexW + texX ];
//                 finalColor = Color3{ c.r, c.g, c.b };
//             }

//             float z = 1.0f / invZ;
//             int idx = y * width + x;
//             if (z < depth[idx]) {
//                 depth[idx] = z;
//                 img[idx] = finalColor;
//             }
//         }
//     }
// }



float3 intersectNear(const float3& A, const float3& B, float nearPlane) {
    float t = (nearPlane - A.z) / (B.z - A.z);
    return float3(
        A.x + t * (B.x - A.x),
        A.y + t * (B.y - A.y),
        nearPlane
    );
}

inline float2 intersect(const float2& A, const float2& B, float t) {
    return A + t * (B - A);
}


std::vector<Triangle> clipTriangleNear(const Triangle& T, float nearPlane) {
    // TODO: optimise to no compute every time
    // 1) who is int front of nearPlane
    bool inA = (T.A.z >= nearPlane);
    bool inB = (T.B.z >= nearPlane);
    bool inC = (T.C.z >= nearPlane);

    int insideCount = (int)inA + (int)inB + (int)inC;

    // Case 1 : evrything good, no clipping
    if (insideCount == 3) {
        return { T };
    }

    // Case 2 : everything back, return void
    if (insideCount == 0) {
        return {};
    }

    // interpolate on ridge
    auto intersectVertex = [&](const float3& P1, const float3& P2,
                               const float2& UV1, const float2& UV2,
                               float nearPlane,
                               float3& outP, float2& outUV) {
        float t = (nearPlane - P1.z) / (P2.z - P1.z);
        outP = float3(
            P1.x + t * (P2.x - P1.x),
            P1.y + t * (P2.y - P1.y),
            nearPlane
        );
        outUV = float2(
            UV1.x + t * (UV2.x - UV1.x),
            UV1.y + t * (UV2.y - UV1.y)
        );
    };

    std::vector<Triangle> result;

    // Case 3 : 1 point inside, 2 outside
    if (insideCount == 1) {

        float3 A, B, C;
        float2 tA, tB, tC;

        // we want that A = inside
        // B et C = outside

        if (inA) {
            A = T.A; tA = T.tA;
            B = T.B; tB = T.tB;
            C = T.C; tC = T.tC;
        } else if (inB) {
            A = T.B; tA = T.tB;
            B = T.C; tB = T.tC;
            C = T.A; tC = T.tA;
        } else {
            A = T.C; tA = T.tC;
            B = T.A; tB = T.tA;
            C = T.B; tC = T.tB;
        }

        // intersections of A-B and A-C awith near plane
        float3 I1, I2;
        float2 tI1, tI2;
        intersectVertex(A, B, tA, tB, nearPlane, I1, tI1);
        intersectVertex(A, C, tA, tC, nearPlane, I2, tI2);

        // only one shoten triangle
        result.push_back(Triangle(
            A,  I1, I2,
            tA, tI1, tI2,
            T.n, T.color
        ));

        return result;
    }

    // Case 4 : 2 points inside, 1 outside
    if (insideCount == 2) {

        // we want A,B = inside, C = outside

        float3 A, B, C;
        float2 tA, tB, tC;

        if (!inA) {
            // B,C inside
            A = T.B; tA = T.tB;
            B = T.C; tB = T.tC;
            C = T.A; tC = T.tA;
        }
        else if (!inB) {
            // A,C inside
            A = T.A; tA = T.tA;
            B = T.C; tB = T.tC;
            C = T.B; tC = T.tB;
        }
        else {
            // A,B inside
            A = T.A; tA = T.tA;
            B = T.B; tB = T.tB;
            C = T.C; tC = T.tC;
        }

        // intersections of A-C and B-C
        float3 I1, I2;
        float2 tI1, tI2;
        intersectVertex(A, C, tA, tC, nearPlane, I1, tI1);
        intersectVertex(B, C, tB, tC, nearPlane, I2, tI2);

        // On obtient un quad A-B-I2-I1 -> 2 triangles :
        //
        //  1) A, B, I1
        //  2) B, I2, I1
        //
        // avec les UV correspondants

        result.push_back(Triangle(
            A,  B,  I1,
            tA, tB, tI1,
            T.n, T.color
        ));

        result.push_back(Triangle(
            B,  I2, I1,
            tB, tI2, tI1,
            T.n, T.color
        ));

        return result;
    }

    return {};
}


bool isBackFaceCamera(const Triangle& T_cam) {
    float3 center = (T_cam.A + T_cam.B + T_cam.C) / 3.0f;
    float3 viewDir = normalize(-1 * center);
    float d = dot(T_cam.n, center);

    return d > 0.0f;
}

inline bool isBehindCamera(const Triangle& T) {
    return T.A.z < 0.1 && T.B.z < 0.1 && T.C.z < 0.1;
}

//MARK: renderAll
void Renderer::renderAll(const std::vector<Triangle>& triangles) {
    std::vector<Triangle> rend;
    rend.reserve(triangles.size());

    // Géométrie en parallèle
    #pragma omp parallel
    {
        std::vector<Triangle> localRend;
        localRend.reserve(SIZE_ALLOC_THREAD);
        #pragma omp for nowait
        for (int i = 0; i < (int)triangles.size(); ++i) {
            const Triangle& T_world = triangles[i];

            Triangle tCam = toCameraSpace(T_world);
            if (isBehindCamera(tCam)) continue; // behind
            if (dot(tCam.A, tCam.n) > 0) continue; // backface

            std::vector<Triangle> clipped = clipTriangleNear(tCam, 0.1f);

            for (const Triangle& tc : clipped) {
                Triangle Tp = toScreenSpace(tc);
                if (Tp == Triangle()) continue;
                localRend.push_back(Tp);
            }
        }

        // Fusion des résultats
        #pragma omp critical
        {
            rend.insert(rend.end(), localRend.begin(), localRend.end());
        }
    }

    // monothread
    // TODO: multithread for raster
    for (const Triangle& T_screen : rend) {
        renderTriangle(T_screen, true);
    }
}



void Renderer::renderAllBuff(const std::vector<Triangle>& triangles) {
    // TODO: use above function and change output / outcome
    std::vector<Triangle> rend;
    rend.reserve(triangles.size());

    #pragma omp parallel
    {
        std::vector<Triangle> localRend;
        localRend.reserve(SIZE_ALLOC_THREAD);

        #pragma omp for nowait
        for (int i = 0; i < (int)triangles.size(); ++i) {
            const Triangle& T_world = triangles[i];

            Triangle tCam = toCameraSpace(T_world);
            if (isBehindCamera(tCam)) continue;
            if (dot(tCam.A, tCam.n) > 0) continue;

            std::vector<Triangle> clipped = clipTriangleNear(tCam, 0.1f);

            for (const Triangle& tc : clipped) {
                Triangle Tp = toScreenSpace(tc);
                if (Tp == Triangle()) continue;
                localRend.push_back(Tp);
            }
        }

        #pragma omp critical
        {
            rend.insert(rend.end(), localRend.begin(), localRend.end());
        }
    }

    int numThreads = omp_get_max_threads();
    int pixelCount = width * height;

    // Buffers par thread
    std::vector<std::vector<Color3>> threadImages(numThreads);
    std::vector<std::vector<float>>  threadDepths(numThreads);

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        // Allouer et initialiser les buffers locaux
        threadImages[tid].assign(pixelCount, Color3{0,0,0});
        threadDepths[tid].assign(pixelCount, INFINITY);

        std::vector<Color3>& img = threadImages[tid];
        std::vector<float>&  dep = threadDepths[tid];

        // Répartition des triangles entre threads
        #pragma omp for nowait
        for (int i = 0; i < (int)rend.size(); ++i) {
            const Triangle& T_screen = rend[i];
            renderTriangle(T_screen, false, &img, &dep);
        }
    }

    resetBuffer();

    for (int idx = 0; idx < pixelCount; ++idx) {
        float bestZ = INFINITY;
        Color3 bestColor = {0,0,0};

        for (int t = 0; t < numThreads; ++t) {
            float z = threadDepths[t][idx];
            if (z < bestZ) {
                bestZ = z;
                bestColor = threadImages[t][idx];
            }
        }

        if (bestZ < INFINITY) {
            depthBuffer[idx] = bestZ;
            imageBuffer[idx] = bestColor;
        }
    }
}




void Renderer::renderMesh(MeshInfo& mesh, bool useBuff) {
    currentTexels = mesh.pixels;
    currentTexW = mesh.texW;
    currentTexH = mesh.texH;
    currentHasTex = mesh.hasTexture;

    if (useBuff) {
        renderAllBuff(mesh.toModelSpace());
    } else {
        renderAll(mesh.toModelSpace());
    }
    

    currentTexels = nullptr;
    currentTexW = currentTexH = 0;
    currentHasTex = false;
}


void Renderer::renderAll(std::vector<MeshInfo>& mesh) {
    for (MeshInfo& m: mesh) {
        renderMesh(m, false);
    }
}


void Renderer::renderTriangleLess(const Triangle& t) {
    Triangle2 T = {float2(t.A.x, t.A.y), float2(t.B.x, t.B.y), float2(t.C.x, t.C.y), t.color};
    std::array<float2, 2> bound = T.getBounds();
    float2 boundMin = bound[0];
    float2 boundMax = bound[1];

    for (int y = (int)boundMin.y; y < (int)boundMax.y; y++) {
        for (int x = (int)boundMin.x; x < (int)boundMax.x; x++) {
            float2 P = float2((float)x, (float)y);
            if (isPointInTriangle(P, T)) imageBuffer[y * width + x] = T.color;
        }
    }
}


void Renderer::resetBuffer() {
    for (int i = 0; i < height * width; i++) {
        imageBuffer[i] = {0, 0, 0};
        depthBuffer[i] = INFINITY;
    }
}



//MARK: loadObj
std::vector<Triangle> Renderer::loadObj(std::string filename, float3 add) {
    return MeshInfo::loadObj(filename).triangles;
}

//MARK: Color

std::vector<Color3> createEmptyColor(int width, int height) {
    std::vector<Color3> c(width * height, Color3{0, 0, 0});
    return c;
}

std::vector<float> createEmptyDepthBuffer(int width, int height) {
    std::vector<float> c(width * height, INFINITY);
    return c;
}

void createTestImage(std::string filename) {
    int width = 64;
    int height = 64;
    std::vector<Color3> color = createEmptyColor(width, height);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            u_int8_t r = static_cast<u_int8_t>((i * 255) / (height - 1));
            u_int8_t g = static_cast<u_int8_t>((j * 255) / (width - 1));
            color[i * width + j] = { r, g, 0 };
        }
    }

    writeImageFile(filename, color, width, height);
}

Color3 randomColor()  {
    return {(int)randomFloatRange(0., 255.), (int)randomFloatRange(0., 255.), (int)randomFloatRange(0., 255.)};
}