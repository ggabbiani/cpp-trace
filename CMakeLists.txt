cmake_minimum_required(VERSION 3.22.2 FATAL_ERROR)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake-sdk/modules;${CMAKE_MODULE_PATH}")
include(cdk)
cdk_setup(VARIABLE GIT WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

project(cpptrace VERSION ${GIT_BRANCH_VERSION} LANGUAGES CXX)

option(OPTION_FUNC_TESTS      "Functional tests"              OFF  )

include(CMakePrintHelpers)
include(CTest)
include(FetchContent)
include(GNUInstallDirs)

###############################################################################
# Fold expression support needs c++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# disabling GNU extension make cmake use -std=c++17 and not -std=gnu++17
set(CMAKE_CXX_EXTENSIONS OFF)

###############################################################################
# disable in-source builds
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
  message(FATAL_ERROR “In-source build detected!”)
endif()

###############################################################################
# default build type set to 'Release'
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  cdk_message(STATUS "Build type set to ${CMAKE_BUILD_TYPE}")
endif()

###############################################################################
# build directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY  "${PROJECT_BINARY_DIR}/lib" )
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY  "${PROJECT_BINARY_DIR}/lib" )
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  "${PROJECT_BINARY_DIR}/bin" )

###############################################################################
# CMake install (per-user) default locations configuration.
# =============================================================================
# CMake decision not to provide a convenient cmake un-install feature, leads to
# problems WHEN MODIFYING THE INSTALLATION DETAILS BEFORE EXECUTING THE XARGS
# DRIVEN UN-INSTALL PROCEDURE. In such a condition subsequent cmake
# installations overwrite the build/install_manifest.txt loosing information
# about the currently installed items. To mitigate the problem CMake
# installation is configured as per-user/single directory basis.
# =============================================================================
# For the CPack install (system-wide installation) see CMakeCPack.cmake.
set_if(CMAKE_INSTALL_PREFIX
  IF_UNIX "$ENV{HOME}/.local"
  # value from Windows environment variable must be converted into a
  # cmake-style path with forward-slashes (/).
  IF_WIN TO_CMAKE_PATH "$ENV{LOCALAPPDATA}\\${CMAKE_PROJECT_NAME}"
)

###############################################################################
# Report to user CMAKE_INSTALL_*
cdk_report("install prefix '${CMAKE_INSTALL_PREFIX}'" "LIB;INCLUDE")
# cdk_message(STATUS "install prefix '${CMAKE_INSTALL_PREFIX}'")
# list(APPEND CMAKE_MESSAGE_INDENT "   ")
# foreach(p LIB INCLUDE)
#   file(TO_NATIVE_PATH ${CMAKE_INSTALL_${p}DIR} _path )
#   string(LENGTH "${p}" _len)
#   math(EXPR _e 7-${_len})
#   string(REPEAT " " ${_e} _spaces)
#   message("${p}${_spaces}: ${_path}")
#   unset(_path)
# endforeach()
# list(POP_BACK CMAKE_MESSAGE_INDENT)

###############################################################################
# pre-requirements
###############################################################################
FetchContent_Declare(
  termcolor
  GIT_REPOSITORY https://github.com/ikalnytskyi/termcolor.git
  GIT_TAG        89f20096bef51de347ec6f99345f65147359bd7c # v2.1.0 + 3 commits (CMake >= 3.5, GCC 13 fix)
)

# Solution to the wrong static lib dependency installation from:
# [cmake - Disable install for FetchContent - Stack Overflow](https://stackoverflow.com/questions/65527126/disable-install-for-fetchcontent)
FetchContent_GetProperties(termcolor)
if(NOT termcolor_POPULATED)
  FetchContent_Populate(termcolor)
  add_subdirectory(${termcolor_SOURCE_DIR} ${termcolor_BINARY_DIR} EXCLUDE_FROM_ALL)
endif()

find_package(Python3 3.10)
if (NOT Python3_FOUND)
  cdk_message(AUTHOR_WARNING "Python3 version >= 3.10 required: no version bump possible")
endif()

###############################################################################
# the library
# target: ${PROJECT_NAME}
# alias : cpp::trace
###############################################################################
add_library(${PROJECT_NAME} STATIC src/trace.cpp)
add_library(cpp::trace ALIAS ${PROJECT_NAME})
target_include_directories(${PROJECT_NAME}
  PUBLIC include
  PRIVATE $<TARGET_PROPERTY:termcolor::termcolor,INTERFACE_INCLUDE_DIRECTORIES>
)
set_target_properties(${PROJECT_NAME} PROPERTIES
  PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/debug/trace.h"
)
install(
  TARGETS
    ${PROJECT_NAME}
  LIBRARY
    COMPONENT dev
  PUBLIC_HEADER
    COMPONENT dev
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/debug"
)

if (OPTION_FUNC_TESTS)
  add_subdirectory(tests-func)
else()
  cdk_message(STATUS "to enable tests build use -DOPTION_FUNC_TESTS=True")
endif()

# cmake_print_properties(TARGETS termcolor ${PROJECT_NAME} PROPERTIES
#   LINK_LIBRARIES
#   INTERFACE_INCLUDE_DIRECTORIES
#   PRIVATE_INCLUDE_DIRECTORIES
#   INTERFACE_LINK_LIBRARIES
#   LINK_INTERFACE_LIBRARIES
#   LINK_DEPENDS
#   PUBLIC_HEADER
# )
