cmake_minimum_required(VERSION 3.20)
project(GR6Router LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GR6Router main.cpp)
target_link_libraries(GR6Router PRIVATE ole32 oleaut32 uuid)

if(MSVC)
    target_compile_options(GR6Router PRIVATE /W4 /permissive- /utf-8)
endif()
