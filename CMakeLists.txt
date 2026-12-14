cmake_minimum_required(VERSION 3.16)
project(can_decoder CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Werror)

add_library(can_decoder src/can_decoder.cpp)
target_include_directories(can_decoder PUBLIC include)

add_executable(can_demo src/main.cpp)
target_link_libraries(can_demo PRIVATE can_decoder)

enable_testing()
add_executable(test_can_decoder tests/test_can_decoder.cpp)
target_link_libraries(test_can_decoder PRIVATE can_decoder)
add_test(NAME can_decoder_tests COMMAND test_can_decoder)
