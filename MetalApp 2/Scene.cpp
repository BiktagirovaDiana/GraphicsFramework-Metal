//
//  Scene.cpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#include "Scene.hpp"

Scene::Scene(Controller* controller, MTL::Device* device)
    : location(device, "Location"), anchor(device, "model"), controller(controller)
{
    anchor.SetTranslation(5.0f, 0.0f, 0.0f);
}

void Scene::UpdateMatrices(CA::MetalDrawable* drawable)
{
    MTL::Texture* drawableTexture = drawable->texture();
    viewMatrix = matrix.ViewMatrix(cameraPosition, cameraTarget, cameraUp);
    projectionMatrix = matrix.ProjectionMatrix(static_cast<int>(drawableTexture->width()), static_cast<int>(drawableTexture->height()),60, 0.001f, 50.0f);
}


void Scene::Draw(MTL::RenderCommandEncoder* encoder, CA::MetalDrawable* drawable)
{
    controller->UpdateDeltaTime();
    controller->UpdateCamera(&cameraTarget, &cameraPosition, cameraUp);
    UpdateMatrices(drawable);
    simd::float3 lightPosition = simd::normalize(simd::float3{0.55f, 0.5f, 0.5f});

    location.Load(encoder);
    location.Draw(encoder, &viewMatrix, &projectionMatrix, cameraPosition, lightPosition);

    anchor.Load(encoder);
    anchor.Draw(encoder, &viewMatrix, &projectionMatrix, cameraPosition, lightPosition);
}
