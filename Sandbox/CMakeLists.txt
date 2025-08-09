cmake_minimum_required(VERSION 3.16)
project(Sandbox LANGUAGES CXX)

set(SANDBOX_SRC
    src/SandboxApp.cpp
    src/main.cpp
)

add_library(Sandbox SHARED ${SANDBOX_SRC})

target_include_directories(Sandbox
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/MiraEngine/include
)

target_link_libraries(Sandbox
    PRIVATE MiraEngine
)

set_target_properties(Sandbox PROPERTIES
    OUTPUT_NAME "Sandbox"
    PREFIX ""
)
