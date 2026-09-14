cmake_minimum_required(VERSION 3.25)
project(m3d VERSION 1.0
 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(m3d INTERFACE)
target_include_directories(m3d INTERFACE include)

option(M3D_BUILD_TESTS	"..."	ON)
