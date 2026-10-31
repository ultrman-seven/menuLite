cmake_minimum_required(VERSION 3.20)

enable_language(C)

set(CMAKE_PROJECT_NAME hello)
project(${CMAKE_PROJECT_NAME})

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

add_executable(${CMAKE_PROJECT_NAME} main.c)
add_subdirectory(../ mu)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
./
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
menuLite
)
