include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.16.0
  EXCLUDE_FROM_ALL
  SYSTEM
)
FetchContent_MakeAvailable(Catch2)

FetchContent_Declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG        1.0.3
  EXCLUDE_FROM_ALL
  SYSTEM
)
set(GLM_BUILD_LIBRARY OFF)
FetchContent_MakeAvailable(glm)

add_executable(m3d_test 
    test_core.cpp
    test_vec2.cpp
    test_vec3.cpp
    test_vec4.cpp
    test_mat3.cpp
    test_mat4.cpp
    test_quat.cpp
    test_interpolate.cpp
    test_intersect.cpp
    test_geometry.cpp
    test_vs_glm.cpp)
target_link_libraries(m3d_test PRIVATE m3d Catch2::Catch2WithMain glm::glm)
target_compile_definitions(m3d_test PRIVATE GLM_FORCE_DEPTH_ZERO_TO_ONE)

add_test(NAME test_core COMMAND m3d_test "[core]")
add_test(NAME test_vec2 COMMAND m3d_test "[vec2]")
add_test(NAME test_vec3 COMMAND m3d_test "[vec3]")
add_test(NAME test_vec4 COMMAND m3d_test "[vec4]")
add_test(NAME test_mat3 COMMAND m3d_test "[mat3]")
add_test(NAME test_mat4 COMMAND m3d_test "[mat4]")
add_test(NAME test_quat COMMAND m3d_test "[quat]")
add_test(NAME test_interpolate COMMAND m3d_test "[interpolate]")
add_test(NAME test_intersect COMMAND m3d_test "[intersect]")
add_test(NAME test_geometry COMMAND m3d_test "[geometry]")
add_test(NAME test_vs_glm COMMAND m3d_test "[vs_glm]")

if(MSVC)
    target_compile_options(m3d_test PRIVATE /W4)
else()
    target_compile_options(m3d_test PRIVATE -Wall -Wextra -Wpedantic)
endif()
