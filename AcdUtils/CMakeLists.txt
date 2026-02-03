message(STATUS "Building AcdUtils")

add_library(acdutils "utils.cpp"
        AcdReader.cpp
)
target_include_directories(acdutils PUBLIC include/)
target_link_libraries(acdutils PUBLIC basicio)
target_link_libraries(acdutils PRIVATE)