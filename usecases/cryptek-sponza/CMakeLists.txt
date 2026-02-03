cmake_minimum_required(VERSION 3.10)

get_filename_component(CURRENT_DIR_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

project(${CURRENT_DIR_NAME})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "main.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PUBLIC tinyobjloader-poc-base)

# Copy shaders from ${SHADERS_PATH} to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${SHADERS_PATH}
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/compiled_shaders
)

# Copy models and textures to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/models
    COMMAND ${CMAKE_COMMAND} -E copy
    ${CMAKE_CURRENT_SOURCE_DIR}/Sponza/sponza.obj
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/models/sponza.obj
)

file(GLOB TGA_FILES "${CMAKE_CURRENT_SOURCE_DIR}/Sponza/textures/*.tga")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/textures
    COMMAND ${CMAKE_COMMAND} -E copy ${TGA_FILES} $<TARGET_FILE_DIR:${PROJECT_NAME}>/textures
)
