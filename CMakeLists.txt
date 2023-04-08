cmake_minimum_required(VERSION 3.22.2 FATAL_ERROR)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake-sdk/modules;${CMAKE_MODULE_PATH}")
include(cdk)
cdk_setup(VARIABLE GIT WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

project(cpptrace VERSION ${GIT_BRANCH_VERSION} LANGUAGES CXX)

option(OPTION_FUNC_TESTS      "Functional tests"              OFF  )

include(CMakePrintHelpers)
include(CTest)
include(FetchContent)

macro(cdk_message mode)
  set(__opts__)
  set(__ones__)
  set(__multi__)
  cmake_parse_arguments(arg "${__opts__}" "${__ones__}" "${__multi__}" ${ARGN})
  string(TOUPPER ${PROJECT_NAME} __project__)
  message(${mode} "${__project__}: " ${arg_UNPARSED_ARGUMENTS})
endmacro(cdk_message)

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
# cmake_print_variables(Python3_FOUND)
if (NOT Python3_FOUND)
  cdk_message(AUTHOR_WARNING "Python3 version >= 3.10 required: no version bump possible")
endif()

get_target_property(termcolor_incs termcolor INTERFACE_INCLUDE_DIRECTORIES)

cmake_print_properties(TARGETS termcolor PROPERTIES
  INTERFACE_INCLUDE_DIRECTORIES
)

add_library(${PROJECT_NAME} STATIC src/trace.cpp)
add_library(cpp::trace ALIAS ${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} BEFORE
  PUBLIC include
  PRIVATE ${termcolor_incs}
)
# target_link_libraries(${PROJECT_NAME} PRIVATE termcolor)

if (OPTION_FUNC_TESTS)
  add_subdirectory(tests-func)
else()
  cdk_message(STATUS "to enable tests build use -DOPTION_FUNC_TESTS=True")
endif()
