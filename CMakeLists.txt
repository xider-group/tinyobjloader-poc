cmake_minimum_required(VERSION 3.10)
project(tinyobjloader-poc)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp" "main.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp" "tinyobjloader/*.h")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})