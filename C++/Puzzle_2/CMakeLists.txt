cmake_minimum_required(VERSION 3.25)

# Only set up the project and standard when building this day on its own
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(Puzzle_2 LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
endif()

add_executable(puzzle_2 main.cpp)

#target_compile_options(puzzle_1 PRIVATE
#    $<$<CXX_COMPILER_ID:GNU>:-fconstexpr-ops-limit=1000000000>
#)