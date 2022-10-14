cmake_minimum_required(VERSION 3.22.2 FATAL_ERROR)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(CMakePrintHelpers)
include(GitUtils)

git_branch_version()
git_repo_name()
# cmake_print_variables(GIT_BRANCH_VERSION GIT_REPO_NAME)

project(${GIT_REPO_NAME} VERSION ${GIT_BRANCH_VERSION} LANGUAGES CXX)
cmake_print_variables(PROJECT_NAME PROJECT_VERSION)

option(OPTION_FUNC_TESTS      "Functional tests"              ON  )

include(CTest)

###############################################################################
# the library

find_package(termcolor QUIET)
cmake_print_variables(termcolor_FOUND)

add_library(trace STATIC
  src/trace.cpp
)
target_include_directories(trace BEFORE PUBLIC include)
if (NOT termcolor_FOUND)
  message(STATUS "Termcolor not found: using built-in")
  target_include_directories(trace BEFORE PUBLIC 3rd-party)
endif()

if (OPTION_FUNC_TESTS)
  add_subdirectory(tests-func)
endif()
