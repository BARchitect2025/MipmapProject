cmake_minimum_required(VERSION 3.20)
project(mipper LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)

add_executable(mipper
    src/main.cpp
)

target_include_directories(mipper PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    /usr/local/include
)

target_link_libraries(mipper PRIVATE
    SDL3::SDL3
)