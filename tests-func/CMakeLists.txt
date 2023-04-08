find_program(DIFF NAMES diff REQUIRED)
if (NOT DIFF)
  cdk_message(FATAL_ERROR "diff program not found")
endif()

add_executable(test.bin test.cpp)
target_link_libraries(test.bin ${PROJECT_NAME} termcolor)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")      # using Clang
    set(DESIRED_RESULT ${CMAKE_CURRENT_SOURCE_DIR}/desired-result-clang.txt)
  elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")   # using GCC
    set(DESIRED_RESULT ${CMAKE_CURRENT_SOURCE_DIR}/desired-result-gcc.txt)
  elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Intel") # using Intel C++
  elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")  # using Visual Studio C++
  endif()
else()
  set(DESIRED_RESULT ${CMAKE_CURRENT_SOURCE_DIR}/dummy-result.txt)
endif()
set(TEST_RESULT ${CMAKE_CURRENT_BINARY_DIR}/test-result.txt)
get_target_property(TEST_DIR test.bin RUNTIME_OUTPUT_DIRECTORY)
if (TEST_DIR)
  set(TEST_BIN "${TEST_DIR}/test.bin")
else()
  set(TEST_BIN "${CMAKE_CURRENT_BINARY_DIR}/test.bin")
endif()
if (DEFINED DESIRED_RESULT)
  configure_file(testdiff.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/testdiff.cmake @ONLY)
  add_test(
    NAME ${PROJECT_NAME}-test
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/testdiff.cmake --verbose
  )
else()
  cdk_message(WARNING "Tests skipped for ${CMAKE_CXX_COMPILER_ID}")
endif()