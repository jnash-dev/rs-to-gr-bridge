cmake_minimum_required(VERSION 3.20)
project(GR6Bridge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GR6Bridge main.cpp)
target_link_libraries(GR6Bridge PRIVATE user32 kernel32 shell32)

if(MSVC)
    target_compile_options(GR6Bridge PRIVATE /W4 /permissive- /utf-8)
endif()
