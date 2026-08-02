cmake_minimum_required(VERSION 3.20)

project(dsa_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dsa_headers INTERFACE)
target_include_directories(dsa_headers INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

function(enable_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
  endif()
endfunction()

add_executable(bracket_check src/main.cpp)
target_link_libraries(bracket_check PRIVATE dsa_headers)
enable_warnings(bracket_check)

enable_testing()
add_executable(bracket_validator_tests tests/test_bracket_validator.cpp)
target_link_libraries(bracket_validator_tests PRIVATE dsa_headers)
enable_warnings(bracket_validator_tests)
add_test(NAME bracket_validator_tests COMMAND bracket_validator_tests)
