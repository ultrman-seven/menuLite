cmake_minimum_required(VERSION 3.20)

project(menuLite)
enable_language(C)

add_library(menuLite INTERFACE)

target_compile_definitions(menuLite INTERFACE
)

target_include_directories(menuLite INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_sources(menuLite INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/menu.c
)
