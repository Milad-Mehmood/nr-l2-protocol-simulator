cmake_minimum_required(VERSION 3.20)
project(nr_l2_protocol_simulator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(NR_L2_BUILD_TESTS "Build simulator tests" ON)

add_library(nr_l2
    src/event_scheduler.cpp
    src/channel.cpp
    src/stack.cpp
)
target_include_directories(nr_l2 PUBLIC include)
target_compile_options(nr_l2 PRIVATE -Wall -Wextra -Wpedantic)

add_executable(nr_l2_demo examples/basic_simulation.cpp)
target_link_libraries(nr_l2_demo PRIVATE nr_l2)

if(NR_L2_BUILD_TESTS)
  enable_testing()
  add_executable(nr_l2_tests tests/test_simulator.cpp)
  target_link_libraries(nr_l2_tests PRIVATE nr_l2)
  add_test(NAME nr_l2_tests COMMAND nr_l2_tests)
endif()
