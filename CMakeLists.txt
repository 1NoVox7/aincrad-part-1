cmake_minimum_required(VERSION 3.16)
project(AincradPrototype LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib 4.0 REQUIRED)

add_executable(aincrad Aincrad.cpp)
target_link_libraries(aincrad PRIVATE raylib)
