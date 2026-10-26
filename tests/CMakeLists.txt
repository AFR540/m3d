include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.16.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(m3d_test 
    test_core.cpp
    test_vec2.cpp
    test_vec3.cpp
    test_vec4.cpp
    test_mat3.cpp
    test_mat4.cpp)
target_link_libraries(m3d_test PRIVATE m3d Catch2::Catch2WithMain)
add_test(NAME test_core COMMAND m3d_test "[core]")
add_test(NAME test_vec2 COMMAND m3d_test "[vec2]")
add_test(NAME test_vec3 COMMAND m3d_test "[vec3]")
add_test(NAME test_vec4 COMMAND m3d_test "[vec4]")
add_test(NAME test_mat3 COMMAND m3d_test "[mat3]")
add_test(NAME test_mat4 COMMAND m3d_test "[mat4]")

if(MSVC)
    target_compile_options(m3d_test PRIVATE /W4)
else()
    target_compile_options(m3d_test PRIVATE -Wall -Wextra -Wpedantic)
endif()
