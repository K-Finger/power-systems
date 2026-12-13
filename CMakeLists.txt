cmake_minimum_required(VERSION 3.20)
project(networksolver CXX)

set(CMAKE_CXX_STANDARD 23)

find_package(Eigen3 REQUIRED NO_MODULE)

add_library(networksolver src/circuit.cpp src/solver.cpp)
target_include_directories(networksolver PUBLIC include)
target_link_libraries(networksolver PRIVATE Eigen3::Eigen)
