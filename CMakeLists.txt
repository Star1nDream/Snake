
cmake_minimum_required(VERSION 3.20)

project(snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

#main game
add_executable(snake code/main.cpp)
target_link_libraries(snake PRIVATE raylib)
target_include_directories(snake PRIVATE include)

#tests
add_executable(texturetest code/texturetest.cpp)
target_link_libraries(texturetest PRIVATE raylib)
target_include_directories(texturetest PRIVATE include)

# set resouce path
target_compile_definitions(texturetest PRIVATE 
    IMG_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/img")


