cmake_minimum_required(VERSION 3.15)
project(TDBParserProject)

set(CMAKE_CXX_STANDARD 17)

# Source and header directories
include_directories(include)
file(GLOB SOURCES src/*.cpp)

# Executable
add_executable(tdbparser ${SOURCES} src/main.cpp)
