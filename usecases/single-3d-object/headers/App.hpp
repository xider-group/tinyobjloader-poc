/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** App
*/

#pragma once

#include <AApp.hpp>

#define MODEL_PATH "resources/models/tutorial_example.obj"
#define TEXTURE_PATH "resources/textures/tutorial_example.png"


class App : public etib::AApp
{
public:
    App();
    ~App();

    void loadModel() override;
};
