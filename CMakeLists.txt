cmake_minimum_required(VERSION 3.21)
project(GDAutoDecorator LANGUAGES CXX)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_23)

# Geode's CMake package supplies setup_geode_mod().
setup_geode_mod(${PROJECT_NAME})
