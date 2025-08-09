add_library(MiraExternal INTERFACE)

# args
target_include_directories(MiraExternal INTERFACE args )

# flecs
set(FLECS_STATIC ON CACHE INTERNAL "" )
set(FLECS_SHARED OFF CACHE INTERNAL "" )
set(FLECS_PIC ON CACHE INTERNAL "" )
set(FLECS_TESTS OFF CACHE INTERNAL "" )
add_subdirectory(flecs)
target_link_libraries(MiraExternal INTERFACE flecs::flecs_static)
target_include_directories(MiraExternal INTERFACE flecs/include)

# glfw
add_subdirectory(glfw)
target_link_libraries(MiraExternal INTERFACE glfw)
target_include_directories(MiraExternal INTERFACE glfw/include)

# OpenGL
find_package(OpenGL REQUIRED)
target_link_libraries(MiraExternal INTERFACE OpenGL::GL)

# spdlog
add_subdirectory(spdlog)
target_link_libraries(MiraExternal INTERFACE spdlog::spdlog)
target_include_directories(MiraExternal INTERFACE spdlog/include)
