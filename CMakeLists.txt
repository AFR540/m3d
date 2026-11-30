cmake_minimum_required(VERSION 3.28)
project(m3d VERSION 1.0
 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(m3d INTERFACE)
target_include_directories(m3d INTERFACE include)

option(M3D_BUILD_TESTS	"Build m3d unit tests"	ON)
if(M3D_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

option(M3D_BUILD_EXAMPLES "Build m3d examples" ON)
if(M3D_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

add_subdirectory(bench)
