add_executable(ascii_cube ascii_cube.cpp)
target_link_libraries(ascii_cube PRIVATE m3d)

if(MSVC)
    target_compile_options(ascii_cube PRIVATE /W4)
else()
    target_compile_options(ascii_cube PRIVATE -Wall -Wextra -Wpedantic)
endif()
