cmake_minimum_required(VERSION 3.22.2 FATAL_ERROR)

# list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
# set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake;${CMAKE_MODULE_PATH}")

include(CMakePrintHelpers)
include(FetchContent)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/GitUtils.cmake)

git_branch_version()
git_repo_name()
# cmake_print_variables(GIT_BRANCH_VERSION GIT_REPO_NAME)

project(${GIT_REPO_NAME} VERSION ${GIT_BRANCH_VERSION} LANGUAGES CXX)
cmake_print_variables(PROJECT_NAME PROJECT_VERSION)

include(CTest)

option(OPTION_FUNC_TESTS      "Functional tests"              ON  )

# fold expression support needs c++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# disabling GNU extension make cmake use -std=c++17 and not -std=gnu++17
set(CMAKE_CXX_EXTENSIONS OFF)

###############################################################################
# the library
###############################################################################

FetchContent_Declare(
  termcolor
  GIT_REPOSITORY https://github.com/ikalnytskyi/termcolor.git
  GIT_TAG        b3cb0f365f8435588df7a6b12a82b2ac5fc1fe95 # v2.1.0
)

FetchContent_MakeAvailable(termcolor)

find_package(Python3 3.10)
cmake_print_variables(Python3_FOUND)
if (NOT Python3_FOUND)
  message(WARNING "Python3 version >= 3.10 required: no version bump possible")
endif()

add_library(trace STATIC
  src/trace.cpp
)
target_include_directories(trace BEFORE PUBLIC include)
target_link_libraries(trace termcolor)

if (OPTION_FUNC_TESTS)
  add_subdirectory(tests-func)
endif()
