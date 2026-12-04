cmake_minimum_required(VERSION 3.16)

project(adaptive_equalizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_library(equalizer_lib src/equalizer.cpp)

target_include_directories(equalizer_lib PUBLIC include)

add_executable(adaptive_equalizer src/main.cpp)

target_link_libraries(adaptive_equalizer PRIVATE equalizer_lib)