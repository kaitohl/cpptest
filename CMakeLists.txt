cmake_minimum_required(VERSION 3.16)
project(cpptest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

find_package(Eigen3 REQUIRED)
find_package(fmt QUIET)
find_package(nlohmann_json 3.2.0 REQUIRED)   # <-- add this

add_executable(cppdemo src/main.cpp)
target_include_directories(cppdemo PRIVATE ${EIGEN3_INCLUDE_DIR})
target_link_libraries(cppdemo PRIVATE nlohmann_json::nlohmann_json)  # <-- add this
if(fmt_FOUND)
  target_link_libraries(cppdemo PRIVATE fmt::fmt)
endif()
