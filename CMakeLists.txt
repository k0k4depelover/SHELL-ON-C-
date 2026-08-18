cmake_minimum_required(VERSION 3.13)

project(shell-starter-cpp)

set(CMAKE_CXX_STANDARD 23)

# 1. PRIMERO definimos el ejecutable y su nombre ("shell")
add_executable(shell
    src/main.cpp
    src/internal_commands.cpp
    src/directory_commands.cpp
)

# 2. DESPUÉS le pegamos las librerías a "shell"
target_link_libraries(shell PRIVATE readline)