//
//  Model.hpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#ifndef Model_hpp
#define Model_hpp

#include <stdio.h>
#include "Parser.hpp"
#include "Matrix.hpp"
#include "Texture.hpp"
#include "Geometry.hpp"

class Model
{
public:
    Model(MTL::Device* device, std::string nameModel);
    void SetTranslation(float x, float y, float z);
    void SetRotation(float x, float y, float z);
    void SetScale(float scale);
    void SetScaleXYZ(float x, float y, float z);
    
    
    void Load(MTL::RenderCommandEncoder* encoder);
    void Draw(MTL::RenderCommandEncoder* encoder, matrix_float4x4* viewMatrix, matrix_float4x4* projectionMatrix, simd::float3 &cameraPosition, simd::float3 &lightDirection);
    
private:
    Geometry geometry;
    //Texture texture;
    Material material;
    Parser parser;
    Matrix matrix;
    matrix_float4x4 _modelMatrix = matrix_identity_float4x4;
    //matrix_float4x4 _viewMatrix = matrix_identity_float4x4;
    //matrix_float4x4 _projectionMatrix = matrix_identity_float4x4;
};

#endif /* Model_hpp */
