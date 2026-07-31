
cmake_minimum_required(VERSION 3.19)
project(NeuralNetwork_CuvaWorks LANGUAGES CUDA CXX)

set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_ARCHITECTURES native)

find_package(CUDAToolkit)


if(NOT ${CUDAToolkit_LIBRARY_ROOT} STREQUAL "")
message("CMAKE_CUDA_ARCHITECTURES: ${CMAKE_CUDA_ARCHITECTURES}")
message("CUDAToolkit_LIBRARY_ROOT: ${CUDAToolkit_LIBRARY_ROOT}")
message("CUDAToolkit_INCLUDE_DIRS: ${CUDAToolkit_INCLUDE_DIRS}")
message("CUDAToolkit_LIBRARY_DIR: ${CUDAToolkit_LIBRARY_DIR}")

file(RENAME "C:\\GitHub\\Neural Network\\Neural Network\\Main.cpp" "C:\\GitHub\\Neural Network\\Neural Network\\Main.cu")

else()
message("library not detected")
file(RENAME "C:\\GitHub\\Neural Network\\Neural Network\\Main.cu" "C:\\GitHub\\Neural Network\\Neural Network\\Main.cpp")
endif()

