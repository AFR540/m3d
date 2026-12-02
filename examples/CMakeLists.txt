add_executable(ascii_cube ascii_cube.cpp)
target_link_libraries(ascii_cube PRIVATE m3d)

if(MSVC)
    target_compile_options(ascii_cube PRIVATE /W4)
else()
    target_compile_options(ascii_cube PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Ejemplo de uso del README: se compila para que la CI compruebe que sigue siendo valido.
add_executable(quickstart quickstart.cpp)
target_link_libraries(quickstart PRIVATE m3d)

if(MSVC)
    target_compile_options(quickstart PRIVATE /W4)
else()
    target_compile_options(quickstart PRIVATE -Wall -Wextra -Wpedantic)
endif()
