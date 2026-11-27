//
//  Renderer.cpp
//  MetalApp
//
//  Created by Macbook on 24.03.2026.
//
#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION

#include "Renderer.hpp"
#include <iostream>

Renderer::Renderer(MTL::Device* device, Controller* controller) : device(device), scene(controller, device)
{
    commandQueue = device->newCommandQueue(); //очередь буффер команд из GPU
    CreateRenderPipeline();
    CreateDepth();
    
}
Renderer::~Renderer()
{
    commandQueue->release(); //освобождаем очередь команд
    pipelineState->release();
    depthStencilState->release();
}



void Renderer::Draw(CA::MetalDrawable* drawable)
{
    if (drawable == nullptr)
    {
        return;
    }
        
    MTL::Texture* drawableTexture = drawable->texture();
    MTL::Texture* depthTexture = depthBuffer.GetDepthTexture();
    if(depthTexture == nullptr || depthTexture->width() != drawableTexture->width() ||depthTexture->height() != drawableTexture->height())
    {
        depthBuffer.CreateDepthTexture(device, drawableTexture->width(), drawableTexture->height());
    }
    
    CreateRenderRenderPassDescriptor(drawable);
    MTL::CommandBuffer* cmdBuf = commandQueue->commandBuffer(); //буфер команд
    MTL::RenderCommandEncoder* encoder = cmdBuf->renderCommandEncoder(renderPassDescriptor);
    encoder->setRenderPipelineState(pipelineState);
    encoder->setDepthStencilState(depthStencilState);
    
    scene.Draw(encoder, drawable);
    encoder->endEncoding();
    cmdBuf->presentDrawable(drawable); //вывод на экран
    cmdBuf->commit(); //отправка буффера команд в очередь из буфферов команд (CommandQueue)
    
    renderPassDescriptor->release(); //свобода

}


void Renderer::CreateDepth()
{
    depthStencilDescriptor = MTL::DepthStencilDescriptor::alloc()->init();
    depthStencilDescriptor->setDepthCompareFunction(MTL::CompareFunctionLess);
    depthStencilDescriptor->setDepthWriteEnabled(true);
    depthStencilState = device->newDepthStencilState(depthStencilDescriptor);
    
    depthStencilDescriptor->release();
}
void Renderer::CreateRenderRenderPassDescriptor(CA::MetalDrawable* drawable)
{
    renderPassDescriptor = MTL::RenderPassDescriptor::alloc()->init();
    //указываем где мы рисуем (текстура для рисования), в нашем случае на экране drawable
    renderPassDescriptor->colorAttachments()->object(0)->setTexture(drawable->texture());
    //очистка экрана
    renderPassDescriptor->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
    //заполнение цветом
    renderPassDescriptor->colorAttachments()->object(0)->setClearColor(MTL::ClearColor::Make(0.55, 0.55, 0.55, 1.0));
    renderPassDescriptor->colorAttachments()->object(0)->setStoreAction(MTL::StoreActionStore);
    
    
    renderPassDescriptor->depthAttachment()->setTexture(depthBuffer.GetDepthTexture());
    renderPassDescriptor->depthAttachment()->setLoadAction(MTL::LoadActionClear); //очистка буффера глубины перед отрисовкой
    renderPassDescriptor->depthAttachment()->setClearDepth(1.0);
    renderPassDescriptor->depthAttachment()->setStoreAction(MTL::StoreActionDontCare);
}

void Renderer::CreateRenderPipeline()
{
    MTL::Library* library = device->newDefaultLibrary(); //берем скомпилированную библиотеку шейдеров метал
    MTL::Function* vertexFunction = library->newFunction(NS::String::string("vertexShader", NS::UTF8StringEncoding));
    MTL::Function* fragmentFunction = library->newFunction(NS::String::string("fragmentShader", NS::UTF8StringEncoding));
    
    //штука для настроек рендера паплайна (просто указывает вертекс/фрагмент шейдер и способ вывода)
    MTL::RenderPipelineDescriptor* pipelineDescriptor = MTL::RenderPipelineDescriptor::alloc()->init();

    pipelineDescriptor-> setVertexFunction(vertexFunction);
    pipelineDescriptor-> setFragmentFunction(fragmentFunction);
    pipelineDescriptor->colorAttachments() ->object(0) ->setPixelFormat(MTL::PixelFormatBGRA8Unorm);
    pipelineDescriptor->setDepthAttachmentPixelFormat(MTL::PixelFormatDepth32Float);
    
    NS::Error* error = nullptr;
    pipelineState = device -> newRenderPipelineState(pipelineDescriptor, &error);
    
    vertexFunction->release();
    fragmentFunction->release();
    pipelineDescriptor->release();
    library->release();
}

