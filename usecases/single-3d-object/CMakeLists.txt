cmake_minimum_required(VERSION 3.10)

project(tiny-obj-loader-single-3d-object)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(headers ${TINYOBJLOADER_HEADERS_DIR})

set(VULKANBASE_HEADERS_DIR ${VulkanBase_SOURCE_DIR}/headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp" "main.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PUBLIC VulkanBase)

# Configure public interface
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${VULKANBASE_HEADERS_DIR}>
        $<INSTALL_INTERFACE:include>
)

# Copy shaders from ${SHADERS_PATH} to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${SHADERS_PATH}
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/compiled_shaders
)

# Copy models and textures to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/models
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/textures
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/textures
)