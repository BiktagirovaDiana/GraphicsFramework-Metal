//
//  LoadFiles.hpp
//  MetalApp 2
//
//  Created by Macbook on 27.11.2026.
//

#ifndef LoadFiles_hpp
#define LoadFiles_hpp

#include <stdio.h>
#include "Parser.hpp"

class LoadFiles
{
public:
    LoadFiles();
    
    void LoadModel(std::string nameModel, Geometry& model, Material& material);
private:
    Parser parser;
    
};

#endif /* LoadFiles_hpp */
