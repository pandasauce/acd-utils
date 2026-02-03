message(STATUS "Building BasicIO")

add_library(basicio "BasicIO.cpp")
target_include_directories(basicio PUBLIC include/)
