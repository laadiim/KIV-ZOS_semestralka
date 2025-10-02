# CLI library
add_library(cli
    src/CLI.cpp
)

target_include_directories(cli
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/adapters
)
