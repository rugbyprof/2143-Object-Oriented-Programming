cmake_minimum_required(VERSION 3.20)
project(ImageTool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to an optimized build if no build type was given.
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Every .cpp in src/ is compiled automatically.
# (Added a new .cpp file? Re-run the configure step: cmake -S . -B build)
file(GLOB IMGTOOL_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(imgtool ${IMGTOOL_SOURCES})

# SYSTEM: the stb headers are third-party code. Marking the folder as a
# system include hides THEIR warnings, so you only see warnings about YOUR code.
target_include_directories(imgtool SYSTEM PRIVATE include)

target_compile_options(imgtool PRIVATE -Wall -Wextra -pedantic)

# Windows (MSYS2 g++): bake the runtime into the .exe so it runs outside
# the MSYS2 shell without "libstdc++-6.dll not found" errors.
if(MINGW)
  target_link_options(imgtool PRIVATE -static)
endif()
