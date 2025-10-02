cmake_minimum_required(VERSION 3.16)
project(KIV_ZOS_semester LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add subdirectories for libraries
add_subdirectory(cli)
add_subdirectory(filesystem)

# Executable
add_executable(${PROJECT_NAME} main.cpp)

# Link libraries
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        cli
        filesystem
)
