//
//  Model.cpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#include "Model.hpp"

Model::Model(MTL::Device* device, std::string nameModel) : parser(device), geometry(device)
{
    parser.OpenModelOBJ(nameModel, &geometry, &material);
}

void Model::SetTranslation(float x, float y, float z)
{
    modelMatrix = matrix.MakeTranslation(x, y, z);
};

void Model::SetRotation(float x, float y, float z)
{
    modelMatrix = matrix.MakeRotation(x, y, z);
}
void Model::SetScaleXYZ(float x, float y, float z)
{
    modelMatrix = matrix.MakeScale(x, y, z);
}
void Model::SetScale(float scale)
{
    modelMatrix = matrix.MakeScale(scale, scale, scale);
}

void Model::Load(MTL::RenderCommandEncoder* encoder)
{
    
    
    encoder -> setVertexBuffer(geometry.buffer.Vertex, 0 ,0);
    encoder -> setVertexBuffer(geometry.buffer.Normal, 0, 4);
    encoder -> setVertexBuffer(geometry.buffer.UV, 0, 7);
    encoder -> setVertexBuffer(geometry.buffer.IndexVertex, 0, 5);
    encoder -> setVertexBuffer(geometry.buffer.IndexNormal, 0, 6);
    encoder -> setVertexBuffer(geometry.buffer.IndexUV, 0, 8);
    
    
    Texture* texture = geometry.GetTexture();
    if (!texture || !texture->GetTexture() || !texture->GetSampler())
    {
        return;
    }
    encoder->setFragmentTexture(texture->GetTexture(), 0);
    encoder->setFragmentSamplerState(texture->GetSampler(), 0);
    
    texture = nullptr;
    MaterialData data = material.GetData();
    encoder->setFragmentBytes(&data,sizeof(data),2);
}

void Model::Draw(MTL::RenderCommandEncoder* encoder, matrix_float4x4* viewMatrix, matrix_float4x4* projectionMatrix, simd::float3 &cameraPosition, simd::float3 &lightDirection)
{
    encoder -> setVertexBytes(&modelMatrix, sizeof(modelMatrix), 1);
    encoder->setVertexBytes(viewMatrix, sizeof(*viewMatrix), 2);
    encoder->setVertexBytes(projectionMatrix, sizeof(*projectionMatrix), 3);
    
    encoder->setFragmentBytes(&cameraPosition, sizeof(cameraPosition), 0);
    encoder->setFragmentBytes(&lightDirection, sizeof(lightDirection), 1);
    
    encoder->drawPrimitives(MTL::PrimitiveTypeTriangle, static_cast<NS::UInteger>(0),static_cast<NS::UInteger>(geometry.data.IndexVertex.size()));
}
