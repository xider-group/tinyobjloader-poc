/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** App
*/

#pragma once

#include <AApp.hpp>

#include <sys/resource.h>

class App : public etib::AApp
{
public:
    App(const std::string &usecaseName);
    ~App();

    void loadModel() override;

    void debug(const std::string &message, bool enableRuntimeLog = false);

    private:
        std::string _debugMessage;
        std::string _modelPath;

};
