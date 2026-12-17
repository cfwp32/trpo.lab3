cmake_minimum_required(VERSION 3.16)
project(lab3_variant24)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories("${CMAKE_SOURCE_DIR}/include")

find_package(Threads REQUIRED)

add_executable(lab3_app main.cpp)
target_link_libraries(lab3_app PRIVATE Threads::Threads)