cmake_minimum_required(VERSION 3.10)
project(tinyobjloader-poc)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp" "main.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp" "tinyobjloader/*.h")

include(FetchContent)

FetchContent_Declare(VulkanBase
    GIT_REPOSITORY https://github.com/etib-corp/VulkanBase.git
    GIT_TAG v1.0.1
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(VulkanBase)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PRIVATE VulkanBase)