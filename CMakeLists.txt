cmake_minimum_required(VERSION 3.31)

project(calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add integration with ctest
include(CTest)

enable_testing()

# Add project subfolder with modules defined there
add_subdirectory(calculation)
add_subdirectory(main)