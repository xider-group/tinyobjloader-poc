cmake_minimum_required(VERSION 3.10)

project(tinyobjloader-poc)

include(FetchContent)

FetchContent_Declare(VulkanBase
    GIT_REPOSITORY https://github.com/etib-corp/VulkanBase.git
    GIT_TAG        main
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(VulkanBase)

set(TINYOBJLOADER_HEADERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tinyobjloader")

set(SHADERS_PATH "${VulkanBase_SOURCE_DIR}/compiled_shaders")

# Automatically discover and add all usecases subdirectories
file(GLOB USECASES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/usecases/*)
foreach(dir ${USECASES})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${dir} AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${dir}/CMakeLists.txt)
        message(STATUS "Found usecase directory: ${dir}")
        add_subdirectory(${dir})
    endif()
endforeach()