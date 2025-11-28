// MetalRenderer.h
#pragma once
#include <vector>
#include "scene.h"   // doit définir `Triangle` et `float3`
#include "matrice.h" // doit définir mat4

// Transforme in-place `triangles` en multipliant par mvp (device-side).
// Les positions renvoyées sont en NDC (clip-space divided by w).
// Retourne true si succès.
bool metalTransformTriangles(std::vector<Triangle> &triangles, const mat4 &mvp);
