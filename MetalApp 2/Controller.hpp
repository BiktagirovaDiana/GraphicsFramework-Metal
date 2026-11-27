//
//  Controller.hpp
//  MetalApp 2
//
//  Created by Macbook on 11.10.2026.
//
#pragma once
#include <iostream>
#include <chrono>
#include <simd/simd.h>
enum class Key
{
    None,
    W,
    A,
    S,
    D,
    Space,
    Shift
};

class Controller
{
public:
    void KeyDown(Key key);
    void KeyUp(Key key);
    bool IsKeyDown(Key key) const;
    void UpdateDeltaTime();
    void UpdateCamera(simd::float3* cameraTarget, simd::float3* cameraPosition, simd::float3 cameraUp);
    

private:
    bool wPressed = false;
    bool aPressed = false;
    bool sPressed = false;
    bool dPressed = false;
    bool spacePressed = false;
    bool shiftPressed = false;
    
    std::chrono::steady_clock::time_point lastFrameTime = std::chrono::steady_clock::now();
    float deltaTime = 0.0f;
};


