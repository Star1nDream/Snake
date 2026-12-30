
cmake_minimum_required(VERSION 3.20)

project(snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

#main game
add_executable(snake #as a variable/ group name 
    code/main.cpp
    code/RSCManager.cpp
    code/menu.cpp
    code/render.cpp
    code/flow.cpp
    code/map.cpp
    code/button.cpp
    code/snake.cpp
    code/slider.cpp
    code/boss/boss.cpp
    code/boss/lachesis.cpp
    code/boss/cthulhu.cpp
    code/boss/pele.cpp
    
    code/dialog.cpp
    code/apple.cpp
    code/booster.cpp
    code/shield.cpp
    code/sub.cpp
    #add other cpp for main game
    )
target_link_libraries(snake PRIVATE raylib)
target_include_directories(snake PRIVATE include)
target_include_directories(snake PRIVATE include/boss)
target_include_directories(snake PRIVATE include/apple)
target_compile_definitions(snake PRIVATE 
    IMG_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/img"
    ADO_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/audio"
    FONT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/font"
    )


#tests
add_executable(testing 
    test/texturetest.cpp
    )
target_link_libraries(testing PRIVATE raylib)
target_include_directories(testing PRIVATE include)
# set resouce path
target_compile_definitions(testing PRIVATE 
    IMG_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource/img")


