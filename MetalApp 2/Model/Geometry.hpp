//
//  Geometry.hpp
//  MetalApp 2
//
//  Created by Macbook on 03.10.2026.
//

#ifndef Geometry_hpp
#define Geometry_hpp

#include "Metal/Metal.hpp"
#include "Texture.hpp"
#include <simd/simd.h>
#include <vector>

struct Vertex
{
    simd::float3 position;
    simd::float4 color;
};
struct Data
{
    std::vector <float> Vertex;
    std::vector <float> Normal;
    std::vector <float> UV;
    std::vector <uint16_t> IndexVertex;
    std::vector <uint16_t> IndexNormal;
    std::vector <uint16_t> IndexUV;
};
struct Buffer
{
    MTL::Buffer* Vertex = nullptr;
    MTL::Buffer* Normal = nullptr;
    MTL::Buffer* UV = nullptr;
    MTL::Buffer* IndexVertex = nullptr;
    MTL::Buffer* IndexNormal = nullptr;
    MTL::Buffer* IndexUV = nullptr;
};

class Geometry
{
public:
    Geometry(MTL::Device* device);
    ~Geometry();
    
    MTL::Buffer* CreateTriangleBuffer();
    MTL::Buffer* CreateSquareBuffer();
    MTL::Buffer* CreateCubeBuffer();
    MTL::Buffer* CreatePlaneBuffer();
    
    void SetData(std::vector <float> Vertex, std::vector <float>  Normal, std::vector <float>  UV, std::vector <uint16_t>  IndexVertex, std::vector <uint16_t> IndexNormal, std::vector <uint16_t> IndexUV);
    void SetBuffer();
    
    void CreateNormal();
    void ClearAll();
    
    void SetTexture(std::string nameTextureModel);
    Texture* GetTexture();
    
    Data data;
    Buffer buffer;
private:
    MTL::Device* device = nullptr;
    Texture* texture = nullptr;
};

#endif /* Geometry_hpp */
