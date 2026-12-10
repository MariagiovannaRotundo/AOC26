cmake_minimum_required (VERSION 3.10)
project (AOC)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_CXX_STANDARD_REQUIRED on)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DNDEBUG -O3 -g -pthread -I ~/include") 

add_executable(main main.cpp)
target_link_libraries(main)
