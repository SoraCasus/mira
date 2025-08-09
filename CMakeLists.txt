cmake_minimum_required(VERSION 4.0)
project(
        Mira
        VERSION 1.0
        DESCRIPTION "MiraEngine"
        LANGUAGES CXX C
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_subdirectory(external)

add_subdirectory(MiraEngine)
add_subdirectory(MiraEditor)
add_subdirectory(Sandbox)
add_subdirectory(Launcher)