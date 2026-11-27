//
//  LoadFiles.cpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#include "LoadFiles.hpp"


void LoadFiles::LoadModel(std::string nameModel, Geometry& model, Material& material)
{
    parser.OpenModelOBJ(nameModel, &model, &material);
}
