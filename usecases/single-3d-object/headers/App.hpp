/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** App
*/

#pragma once

#include <AApp.hpp>

class App : public etib::AApp
{
public:
    App();
    ~App();

    void loadModel() override;

    void debug(const std::string &message, bool enableRuntimeLog = false);

    private:
        std::string _debugMessage;
};
