cmake_minimum_required(VERSION 2.8)
project(trace)

###############################################################################
# common compilation flags and environment setup
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -fPIC")
include_directories(BEFORE include)

###############################################################################
# the library
add_library(trace STATIC
src/trace.cpp
)
