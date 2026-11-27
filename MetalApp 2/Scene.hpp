//
//  Scene.hpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#ifndef Scene_hpp
#define Scene_hpp

#include "QuartzCore/CAMetalDrawable.hpp"
#include "Metal/Metal.hpp"
#include "Controller.hpp"
#include "Model.hpp"
#include <stdio.h>
#include <chrono>
#include <simd/simd.h>

class Scene
{
public:
    Scene(Controller* controller, MTL::Device* device);
    void Draw(MTL::RenderCommandEncoder* encoder, CA::MetalDrawable* drawable);
    
private:
    void UpdateMatrices(CA::MetalDrawable* drawable);
    
    simd_float3 cameraTarget = {0.0f, 0.0f, 0.0f};
    simd_float3 cameraUp = {0.0f, 1.0f, 0.0f};
    simd_float3 cameraPosition = {0.0f, 0.0f, 5.0f};
    
    Matrix matrix;
    matrix_float4x4 viewMatrix = matrix_identity_float4x4;
    matrix_float4x4 projectionMatrix = matrix_identity_float4x4;
    
    Model location;
    Model anchor;

    Controller* controller = nullptr;
    

};

#endif /* Scene_hpp */
