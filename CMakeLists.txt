cmake_minimum_required(VERSION 3.10)

project(tinyobjloader-poc-base)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

include_directories(headers ${TINYOBJLOADER_HEADERS_DIR})

set(VULKANBASE_HEADERS_DIR ${VulkanBase_SOURCE_DIR}/headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp")

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PUBLIC VulkanBase)

# Configure public interface
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${VULKANBASE_HEADERS_DIR}>
        $<INSTALL_INTERFACE:include>
)


# Automatically discover and add all usecases subdirectories
file(GLOB USECASES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/usecases/*)

foreach(dir ${USECASES})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${dir} AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${dir}/CMakeLists.txt)
        message(STATUS "Found usecase directory: ${dir}")
        add_subdirectory(${dir})
    endif()
endforeach()