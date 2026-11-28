//
//  Geometry.cpp
//  MetalApp 2
//
//  Created by Macbook on 03.10.2026.
//

#include "Geometry.hpp"

Geometry::Geometry(MTL::Device* device) : device(device)
{
    
}

Geometry::~Geometry()
{
    if(buffer.Vertex)
    {
        buffer.Vertex->release();
    }
    if(buffer.Normal)
    {
        buffer.Normal->release();
    }
    if(buffer.UV)
    {
        
        buffer.UV->release();
    }
    if(buffer.IndexVertex)
    {
        buffer.IndexVertex->release();
    }
    if(buffer.IndexNormal)
    {
        buffer.IndexNormal->release();
    }
    
    if(buffer.IndexUV)
    {
        buffer.IndexUV->release();
    }
    
    if(!data.Vertex.empty())
    {
        data.Vertex.clear();
    }
    if(!data.Normal.empty())
    {
        data.Normal.clear();
    }
    if(!data.UV.empty())
    {
        data.UV.clear();
    }
    if(!data.IndexVertex.empty())
    {
        data.IndexVertex.clear();
    }
    if(!data.IndexNormal.empty())
    {
        data.IndexNormal.clear();
    }
    if(!data.IndexUV.empty())
    {
        data.IndexUV.clear();
    }
    
}

void Geometry::SetData(std::vector <float> Vertex, std::vector <float>  Normal, std::vector <float>  UV, std::vector <uint16_t>  IndexVertex, std::vector <uint16_t> IndexNormal, std::vector <uint16_t> IndexUV)
{
    data.Vertex = Vertex;
    data.Normal = Normal;
    data.UV = UV;
    data.IndexVertex = IndexVertex;
    data.IndexNormal = IndexNormal;
    data.IndexUV = IndexUV;
    SetBuffer();
    
}
 
void Geometry::SetBuffer()
{
    if (buffer.Vertex)
    {
           buffer.Vertex->release();
           buffer.Vertex = nullptr;
    }
    if (buffer.Normal)
    {
           buffer.Normal->release();
           buffer.Normal = nullptr;
    }
    if(buffer.UV)
    {
        buffer.Normal->release();
        buffer.Normal = nullptr;
    }
    
    if (buffer.IndexVertex)
    {
           buffer.IndexVertex->release();
           buffer.IndexVertex = nullptr;
    }
    if (buffer.IndexNormal)
    {
           buffer.IndexNormal->release();
           buffer.IndexNormal = nullptr;
    }
    if(buffer.IndexUV)
    {
        buffer.IndexUV->release();
        buffer.IndexUV = nullptr;
    }
    
    buffer.Vertex = device->newBuffer(data.Vertex.data(),data.Vertex.size() * sizeof(float), MTL::ResourceStorageModeShared);
    
    buffer.UV = device->newBuffer(data.UV.data(),data.UV.size() * sizeof(float), MTL::ResourceStorageModeShared);
    if(!data.Normal.empty())
    {
        buffer.Normal = device->newBuffer(data.Normal.data(),data.Normal.size() * sizeof(float), MTL::ResourceStorageModeShared);
        buffer.IndexNormal = device->newBuffer(data.IndexNormal.data(),data.IndexNormal.size() * sizeof(float), MTL::ResourceStorageModeShared);
    }
    else
    {
        CreateNormal();
    }
    
    buffer.IndexVertex = device->newBuffer(data.IndexVertex.data(),data.IndexVertex.size() * sizeof(float), MTL::ResourceStorageModeShared);
    
    buffer.IndexUV = device->newBuffer(data.IndexUV.data(),data.IndexUV.size() * sizeof(float), MTL::ResourceStorageModeShared);
}

MTL::Buffer* Geometry::CreateTriangleBuffer()
{
    
    float triangleVertices[] =
    {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };
    
    //возвращаем данные вершин треугольника для буффера
    return device->newBuffer(triangleVertices,sizeof(triangleVertices),MTL::ResourceStorageModeShared);
}
MTL::Buffer* Geometry::CreateSquareBuffer()
{
    float squareVertices[] =
    {
        0.5f,  0.5f, 0.0f,
       -0.5f, 0.5f, 0.0f,
       -0.5f, -0.5f, 0.0f,
        
        0.5f,  0.5f, 0.0f,
       0.5f, -0.5f, 0.0f,
       -0.5f, -0.5f, 0.0f,
    };
    
    //возвращаем данные вершин треугольника для буффера
    return device->newBuffer(squareVertices,sizeof(squareVertices),MTL::ResourceStorageModeShared);
}

MTL::Buffer* Geometry::CreateCubeBuffer()
{
    float cubeVertices[] =
    {
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
        
        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f
    };
    return device->newBuffer(cubeVertices, sizeof(cubeVertices), MTL::ResourceStorageModeShared);
}

void Geometry::CreateNormal()
{
    if(!data.Normal.empty())
    {
        data.Normal.clear();
    }
    if(!data.IndexNormal.empty())
    {
        data.IndexNormal.clear();
    }
    std::vector <simd::float3> positionVertex;
    for (int i = 1; i != data.Vertex.size() + 1; i++)
    {
        if(i % 3 == 0)
        {
            
            simd::float3 position =
            {
                data.Vertex[i-3], data.Vertex[i-2], data.Vertex[i-1]
            };
            
            positionVertex.push_back(position);
        }
    }
    for(int i = 1; i != data.IndexVertex.size(); i++)
    {
        if(i % 3 == 0)
        {
            simd::float3 A = positionVertex[data.IndexVertex[i-3]];
            simd::float3 B = positionVertex[data.IndexVertex[i-2]];
            simd::float3 C = positionVertex[data.IndexVertex[i-1]];
            
            simd::float3 AB = B - A;
            simd::float3 AC = C - A;
            
            simd::float3 N = simd_normalize(simd::cross(AB, AC));
       
            
            data.Normal.push_back(N.x);
            data.Normal.push_back(N.y);
            data.Normal.push_back(N.z);
                        
            data.IndexNormal.push_back((i-1)/3);
            data.IndexNormal.push_back((i-1)/3);
            data.IndexNormal.push_back((i-1)/3);
        }
    }
    buffer.Normal = device->newBuffer(data.Normal.data(), data.Normal.size() * sizeof(float), MTL::ResourceStorageModeShared);
    buffer.IndexNormal = device->newBuffer(data.IndexNormal.data(), data.IndexNormal.size() * sizeof(uint16_t), MTL::ResourceStorageModeShared);
}

void Geometry::ClearAll()
{
    
    data.Vertex.clear();
    data.Normal.clear();
    data.UV.clear();
    data.IndexVertex.clear();
    data.IndexNormal.clear();
    data.IndexUV.clear();
    
    if(!(buffer.Vertex == nullptr))
    {
        buffer.Vertex->release();
    }
    if(!(buffer.Normal == nullptr))
    {
        buffer.Normal->release();
    }
    if(!(buffer.UV == nullptr))
    {
        buffer.UV->release();
    }
    if(!(buffer.IndexVertex == nullptr))
    {
        buffer.IndexVertex->release();
    }
    if(!(buffer.IndexNormal == nullptr))
    {
        buffer.IndexNormal->release();
    }
    if(!(buffer.IndexUV == nullptr))
    {
        buffer.IndexUV->release();
    }
};

void Geometry::SetTexture(std::string nameTextureModel)
{
    texture = new Texture(nameTextureModel, device);
};
Texture*  Geometry::GetTexture()
{
    return texture;
};
