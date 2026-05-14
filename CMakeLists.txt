cmake_minimum_required(VERSION 3.10)
project(media_scanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(media_scanner
    src/main.cpp
    src/scanner.cpp
    src/json_writer.cpp
)

target_include_directories(media_scanner PRIVATE src)