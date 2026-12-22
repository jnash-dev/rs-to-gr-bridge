cmake_minimum_required(VERSION 3.20)
project(GR6AudioBridge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GR6AudioBridge main.cpp)

target_link_libraries(GR6AudioBridge PRIVATE
    ole32
    oleaut32
    uuid
    shlwapi
)

if(MSVC)
    target_compile_options(GR6AudioBridge PRIVATE /W4 /permissive- /utf-8)
endif()
