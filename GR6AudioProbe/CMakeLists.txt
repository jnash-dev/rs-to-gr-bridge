cmake_minimum_required(VERSION 3.20)
project(GR6AudioProbe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(GR6AudioProbe SHARED probe.cpp)
target_link_libraries(GR6AudioProbe PRIVATE ole32 oleaut32 uuid)

add_executable(GR6ProbeLauncher launcher.cpp)
target_link_libraries(GR6ProbeLauncher PRIVATE ole32 shlwapi)

if(MSVC)
    target_compile_options(GR6AudioProbe PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(GR6ProbeLauncher PRIVATE /W4 /permissive- /utf-8)
endif()
