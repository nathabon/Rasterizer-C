// MetalRenderer
#pragma once
#include <vector>
#include "scene.hpp"   // doit définir `Triangle` et `float3`
#include "matrice.hpp" // doit définir mat4

// Transforme in-place `triangles` en multipliant par mvp (device-side).
// Les positions renvoyées sont en NDC (clip-space divided by w).
// Retourne true si succès.
bool metalTransformTriangles(std::vector<Triangle> &triangles, const mat4 &mvp);
