//
//  Renderer.hpp
//  MetalApp
//
//  Created by Macbook on 24.03.2026.
//

#ifndef Renderer_hpp
#include "Metal/Metal.hpp"
#include "Geometry.hpp"
#include "Matrix.hpp"
#include "QuartzCore/CAMetalDrawable.hpp"
#include "DepthBuffer.hpp"

#include "Controller.hpp"
#include "Parser.hpp"
#include "Texture.hpp"
#include "Material.hpp"
#include "Scene.hpp"
#include <chrono>
#include <simd/simd.h>
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION


class Renderer
{
public:
    Renderer(MTL::Device* device, Controller* controller);
    ~Renderer();
    
   
    void Draw(CA::MetalDrawable* drawable);

    void CreateRenderPipeline();
    void CreateRenderRenderPassDescriptor(CA::MetalDrawable* drawable);
    void CreateDepth();
    
private:
    MTL::RenderPipelineState* pipelineState = nullptr;
    MTL::RenderPassDescriptor* renderPassDescriptor = nullptr;
    MTL::DepthStencilState* depthStencilState = nullptr;
    MTL::DepthStencilDescriptor* depthStencilDescriptor = nullptr;
    
    Controller* controller = nullptr;
    MTL::Device* device = nullptr;
    MTL::CommandQueue* commandQueue = nullptr; //очередь буффер команд из GPU
    
    Matrix matrix;
    DepthBuffer depthBuffer;
    
    Scene scene;
    
};

#define Renderer_hpp

#include <stdio.h>

#endif /* Renderer_hpp */
