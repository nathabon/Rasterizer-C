// MetalRenderer.mm
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <simd/simd.h>

#include "MetalRenderer.h"
#include <cstring>
#include <iostream>

// On suppose Triangle POD : struct Triangle { float3 A,B,C; float3 n; Color3 color; };
// On n'utilise ici que A,B,C ; la taille doit correspondre côté C++.
// Si ta structure est différente, adapte la struct GPU ci-dessous.

struct TriangleGPU {
    simd_float3 A;
    float pad0;
    simd_float3 B;
    float pad1;
    simd_float3 C;
    float pad2;
    // on laisse le reste ignoré (padding) ; évite d'écrire au-delà
};

// Uniforms : MVP matrix (column-major for Metal simd_float4x4 is column-major)
struct Uniforms {
    simd_float4x4 mvp;
    uint32_t triCount;
    uint32_t pad[3];
};

// Computes projected positions = (mvp * float4(pos,1)).xyz / w
static const char *kShaderSource = R"(
#include <metal_stdlib>
using namespace metal;

struct TriangleGPU {
    float3 A;
    float pad0;
    float3 B;
    float pad1;
    float3 C;
    float pad2;
};

struct Uniforms {
    float4x4 mvp;
    uint triCount;
    uint pad0;
    uint pad1;
    uint pad2;
};

kernel void transform_triangles(const device TriangleGPU* inTriangles [[ buffer(0) ]],
                                device TriangleGPU* outTriangles [[ buffer(1) ]],
                                constant Uniforms& u [[ buffer(2) ]],
                                uint gid [[ thread_position_in_grid ]]) {
    if (gid >= u.triCount) return;

    TriangleGPU t = inTriangles[gid];

    float4 a4 = u.mvp * float4(t.A, 1.0);
    float aw = a4.w != 0.0 ? a4.w : 1e-6;
    float3 a_ndc = a4.xyz / aw;

    float4 b4 = u.mvp * float4(t.B, 1.0);
    float bw = b4.w != 0.0 ? b4.w : 1e-6;
    float3 b_ndc = b4.xyz / bw;

    float4 c4 = u.mvp * float4(t.C, 1.0);
    float cw = c4.w != 0.0 ? c4.w : 1e-6;
    float3 c_ndc = c4.xyz / cw;

    TriangleGPU outT;
    outT.A = a_ndc;
    outT.B = b_ndc;
    outT.C = c_ndc;
    outTriangles[gid] = outT;
}
)";

bool metalTransformTriangles(std::vector<Triangle> &triangles, const mat4 &mvp) {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device) {
            std::cerr << "Metal not supported on this device.\n";
            return false;
        }

        NSError *error = nil;
        id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:kShaderSource]
                                                  options:nil
                                                    error:&error];
        if (!lib) {
            std::cerr << "Failed to compile Metal shader: "
                      << [[error localizedDescription] UTF8String] << "\n";
            return false;
        }

        id<MTLFunction> func = [lib newFunctionWithName:@"transform_triangles"];
        if (!func) {
            std::cerr << "Failed to get function transform_triangles\n";
            return false;
        }

        id<MTLComputePipelineState> cps = [device newComputePipelineStateWithFunction:func error:&error];
        if (!cps) {
            std::cerr << "Failed to create pipeline: "
                      << [[error localizedDescription] UTF8String] << "\n";
            return false;
        }

        id<MTLCommandQueue> queue = [device newCommandQueue];

        // Prepare GPU buffers
        size_t triCount = triangles.size();
        if (triCount == 0) return true;

        // Build a contiguous TriangleGPU array from C++ Triangle vector.
        std::vector<TriangleGPU> src(triCount);
        for (size_t i = 0; i < triCount; ++i) {
            // Map from Triangle to TriangleGPU: adapt if your Triangle layout differs
            src[i].A = { triangles[i].A.x, triangles[i].A.y, triangles[i].A.z };
            src[i].B = { triangles[i].B.x, triangles[i].B.y, triangles[i].B.z };
            src[i].C = { triangles[i].C.x, triangles[i].C.y, triangles[i].C.z };
        }

        id<MTLBuffer> inBuf = [device newBufferWithLength:src.size() * sizeof(TriangleGPU)
                                                  options:MTLResourceStorageModeShared];
        memcpy(inBuf.contents, src.data(), src.size() * sizeof(TriangleGPU));

        id<MTLBuffer> outBuf = [device newBufferWithLength:src.size() * sizeof(TriangleGPU)
                                                   options:MTLResourceStorageModeShared];

        // Prepare uniforms
        Uniforms u;
        // Copy mvp - need to ensure correct memory layout/row-vs-col major
        // Here we assume mat4::tab stores column-major compatible with Metal's simd_float4x4.
        // If your mat4 is row-major, transpose it before copy.
        memcpy(&u.mvp, mvp.tab.data(), sizeof(u.mvp));
        u.triCount = (uint32_t)triCount;

        id<MTLBuffer> uniBuf = [device newBufferWithLength:sizeof(Uniforms)
                                                 options:MTLResourceStorageModeShared];
        memcpy(uniBuf.contents, &u, sizeof(Uniforms));

        id<MTLCommandBuffer> cmd = [queue commandBuffer];
        id<MTLComputeCommandEncoder> enc = [cmd computeCommandEncoder];

        [enc setComputePipelineState:cps];
        [enc setBuffer:inBuf offset:0 atIndex:0];
        [enc setBuffer:outBuf offset:0 atIndex:1];
        [enc setBuffer:uniBuf offset:0 atIndex:2];

        MTLSize grid = MTLSizeMake((NSUInteger)triCount, 1, 1);
        NSUInteger w = cps.threadExecutionWidth;
        MTLSize tg = MTLSizeMake(w, 1, 1);
        [enc dispatchThreads:grid threadsPerThreadgroup:tg];

        [enc endEncoding];
        [cmd commit];
        [cmd waitUntilCompleted];

        // Read back results
        void *outPtr = outBuf.contents;
        TriangleGPU *outData = reinterpret_cast<TriangleGPU*>(outPtr);
        for (size_t i = 0; i < triCount; ++i) {
            // outData contains NDC positions (x,y,z with -1..1). Convert to whatever you need.
            triangles[i].A.x = outData[i].A.x;
            triangles[i].A.y = outData[i].A.y;
            triangles[i].A.z = outData[i].A.z;

            triangles[i].B.x = outData[i].B.x;
            triangles[i].B.y = outData[i].B.y;
            triangles[i].B.z = outData[i].B.z;

            triangles[i].C.x = outData[i].C.x;
            triangles[i].C.y = outData[i].C.y;
            triangles[i].C.z = outData[i].C.z;
        }

        return true;
    } // autoreleasepool
}
