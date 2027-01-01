cmake_minimum_required(VERSION 3.20)
project(CPUStudio3D VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(CPUStudio3D WIN32 src/main.cpp)
target_compile_definitions(CPUStudio3D PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(CPUStudio3D PRIVATE user32 gdi32)
if(MINGW)
  target_link_options(CPUStudio3D PRIVATE -municode)
endif()
