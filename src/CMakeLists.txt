# Building a Python module from C++. CMake should be used for this task.
cmake_minimum_required(VERSION 3.15)
project(mmap_eigen_py LANGUAGES CXX)

# Point CMake to conda environment for finding packages
set(CMAKE_PREFIX_PATH "$ENV{CONDA_PREFIX}" ${CMAKE_PREFIX_PATH})
# Use FindPython mode
set(PYBIND11_FINDPYTHON ON)

# Find packages installed in conda environment
find_package(Eigen3 3.3 REQUIRED NO_MODULE)
find_package(Armadillo REQUIRED)
find_package(pybind11 REQUIRED)

# Eigen module
pybind11_add_module(pybind_wrapper_eigen pybind_wrapper_eigen.cpp)
target_link_libraries(pybind_wrapper_eigen PRIVATE Eigen3::Eigen)
target_include_directories(pybind_wrapper_eigen PRIVATE .)

# Armadillo module
pybind11_add_module(pybind_wrapper_arma pybind_wrapper_arma.cpp)
target_link_libraries(pybind_wrapper_arma PRIVATE ${ARMADILLO_LIBRARIES})
target_include_directories(pybind_wrapper_arma PRIVATE ${ARMADILLO_INCLUDE_DIRS} .)
