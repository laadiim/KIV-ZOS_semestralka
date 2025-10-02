# Filesystem library
add_library(filesystem
    src/Filesystem.cpp
    src/Command.cpp
)

target_include_directories(filesystem
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/adapters
)
