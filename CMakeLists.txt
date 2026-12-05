cmake_minimum_required(VERSION 3.30)
project(aoc27 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -flto=auto -DNDEBUG")

file(GLOB DAY_SOURCES ${CMAKE_SOURCE_DIR}/src/day*.cc)

foreach(src IN LISTS DAY_SOURCES)
  get_filename_component(name ${src} NAME_WE)
  if(name MATCHES "^day[0-9]+$")
    add_executable(${name} ${src} ${CMAKE_SOURCE_DIR}/src/aoc.cc)
  endif()
endforeach()
