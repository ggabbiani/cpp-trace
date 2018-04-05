cmake_minimum_required(VERSION 3.9.1 FATAL_ERROR)
project(trace VERSION 0.1.5 LANGUAGES CXX)

###############################################################################
# common compilation flags and environment setup
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -fPIC")
include_directories(BEFORE include)

###############################################################################
# the library
add_library(trace STATIC
src/trace.cpp
)
