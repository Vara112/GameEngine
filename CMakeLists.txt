cmake_minimum_required(VERSION 3.20)
project(SticksAndStones LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 CONFIG REQUIRED)

add_executable(sticks-and-stones
    main.cpp
    game/Game.cpp
    external/glad/src/gl.c
)

target_compile_features(sticks-and-stones PRIVATE cxx_std_20)
target_include_directories(sticks-and-stones PRIVATE external/glad/include)
target_link_libraries(sticks-and-stones PRIVATE SDL3::SDL3 ${CMAKE_DL_LIBS})