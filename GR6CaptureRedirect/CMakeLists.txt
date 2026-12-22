cmake_minimum_required(VERSION 3.25)
project(GR6CaptureRedirect LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(GR6CaptureRedirect SHARED probe.cpp)
target_link_libraries(GR6CaptureRedirect PRIVATE ole32 oleaut32 propsys uuid)

add_executable(GR6CaptureLauncher launcher.cpp)
target_link_libraries(GR6CaptureLauncher PRIVATE shlwapi)
