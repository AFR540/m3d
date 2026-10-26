add_executable(bench_vec 
    EXCLUDE_FROM_ALL bench_vec.cpp)

target_link_libraries(bench_vec PRIVATE m3d)

if(MSVC)
    target_compile_options(bench_vec PRIVATE /W4)
else()
    target_compile_options(bench_vec PRIVATE -Wall -Wextra -Wpedantic)
endif()

