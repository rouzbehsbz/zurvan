cmake_minimum_required(VERSION 3.20)

project(zurvan LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(zurvan STATIC
    src/world.cpp
    src/entity.cpp
    src/command.cpp
)

target_compile_features(zurvan PUBLIC cxx_std_23)

target_include_directories(zurvan PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)