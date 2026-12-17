cmake_minimum_required(VERSION 3.20)

project(cbounded++ VERSION 1.0 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(cbounded++
  src/main.cpp
  src/ssa_navigator.cpp
)
target_include_directories(cbounded++
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(cbounded++ PRIVATE cxx_std_20)
