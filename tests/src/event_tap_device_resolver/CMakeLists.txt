cmake_minimum_required(VERSION 3.24 FATAL_ERROR)

include (../../tests.cmake)

project (karabiner_test)

include_directories(${CMAKE_CURRENT_LIST_DIR}/../../../src/apps/CoreService/include)

add_executable(
  karabiner_test
  src/test.cpp
)

target_link_libraries(
  karabiner_test
  pqrs_duktape
)
