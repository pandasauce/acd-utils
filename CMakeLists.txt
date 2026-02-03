cmake_minimum_required(VERSION 3.26)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif ()

project("acd-utils")

find_package(argparse CONFIG REQUIRED)

add_subdirectory(BasicIO)
add_subdirectory(AcdUtils)

add_executable(acdutil "acdutil.cpp")
target_link_libraries(acdutil PRIVATE acdutils argparse::argparse)

add_executable(acdls "acdls.cpp")
target_link_libraries(acdls PRIVATE acdutils argparse::argparse)
