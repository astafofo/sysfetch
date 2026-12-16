cmake_minimum_required(VERSION 3.16)
project(sysfetch LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "sysfetch requires Windows")
endif()

add_executable(sysfetch main.cpp)
target_compile_features(sysfetch PRIVATE cxx_std_17)
