/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** App
*/

#include "App.hpp"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>


size_t getMemoryUsageKB()
{
    rusage usage{};
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss; // en KB
}

App::App(const std::string &usecaseName)
{
    std::string appName = "TinyObjLoader - PoC - " + usecaseName;
    Version version(1, 0, 0);
    std::string engineName = "No Engine";
    Version engineVersion(1, 0, 0);

    _appName = appName;
    _appVersion = new Version(version._major, version._minor, version._patch);
    _engineName = engineName;
    _engineVersion = new Version(engineVersion._major, engineVersion._minor, engineVersion._patch);

    _textureFolderPath = "textures/";

    auto modelsFolderContent = std::filesystem::directory_iterator("models/");
    std::cout << "Loading model from path: " << _modelPath << std::endl;
    _modelPath = "models/" + modelsFolderContent->path().filename().string();
}

App::~App()
{
    std::string cwd = std::filesystem::current_path();
    std::string usecaseName = cwd.substr(cwd.find_last_of("/\\") + 1);
    std::ofstream debugFile(usecaseName + ".txt", std::ios::out);

    if (debugFile.is_open()) {
        debugFile << _debugMessage;
        debugFile.close();
    }

    std::cout << "Debug log saved to '" << usecaseName << ".txt'" << std::endl;
}

void App::loadModel()
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;
    std::unordered_map<Vertex, uint32_t> uniqueVertices{};

    uint32_t meshVertexCount = 0;
    auto start = std::chrono::system_clock::now();

    auto memBefore = getMemoryUsageKB();
    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, _modelPath.c_str())) {
        throw std::runtime_error(warn + err);
    }
    auto memAfter = getMemoryUsageKB();

    std::string memInKB = std::to_string(memAfter - memBefore) + " KB";
    std::string memInMB = std::to_string((memAfter - memBefore) / 1024.0) + " MB";
    debug("Memory used to load model: " + memInKB + " (" + memInMB + ")", true);

    auto end = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    debug("Loaded model '" + _modelPath + "' in " + std::to_string(duration) + " ms.", true);

    start = std::chrono::system_clock::now();
    memBefore = getMemoryUsageKB();
    for (const auto& shape : shapes) {
        for (const auto& index : shape.mesh.indices) {
            Vertex vertex{};

            vertex.pos = {
                attrib.vertices[3 * index.vertex_index + 0],
                attrib.vertices[3 * index.vertex_index + 1],
                attrib.vertices[3 * index.vertex_index + 2]
            };

            vertex.texCoord = {
                attrib.texcoords[2 * index.texcoord_index + 0],
                attrib.texcoords[2 * index.texcoord_index + 1]
            };

            vertex.color = {1.0f, 1.0f, 1.0f};

            vertex.texCoord = {
                attrib.texcoords[2 * index.texcoord_index + 0],
                1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
            };

            if (uniqueVertices.count(vertex) == 0) {
                uniqueVertices[vertex] = static_cast<uint32_t>(_vertices.size());
                _vertices.push_back(vertex);
            }

            _indices.push_back(uniqueVertices[vertex]);
        }
        meshVertexCount += static_cast<uint32_t>(shape.mesh.indices.size());
    }
    memAfter = getMemoryUsageKB();
    end = std::chrono::system_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    memInKB = std::to_string(memAfter - memBefore) + " KB";
    memInMB = std::to_string((memAfter - memBefore) / 1024.0) + " MB";

    debug("Processed model data memory usage: " + memInKB + " (" + memInMB + ")", true);
    debug("Processed model data in " + std::to_string(duration) + " ms.", true);
    debug("Total mesh vertex count: " + std::to_string(meshVertexCount), true);
}

void App::debug(const std::string &message, bool enableRuntimeLog)
{
    if (enableRuntimeLog) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);

        std::cout << "[DEBUG] " << std::ctime(&time) << message << std::endl;
    }

    if (_debugMessage.empty()) {
        _debugMessage = message;
    } else {
        _debugMessage += "\n" + message;
    }
}
