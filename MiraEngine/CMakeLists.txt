find_package(OpenGL REQUIRED)

add_library(
        MiraEngine SHARED
        src/Core/Window.cpp include/MiraEngine/Core/Window.hpp
        include/MiraEngine/MiraEngine.hpp
        src/Core/GlfwWindow.hpp
        src/Render/Renderer.cpp include/MiraEngine/Render/Renderer.hpp
        src/glad/src/gl.c src/glad/include/glad/gl.h src/glad/include/KHR/khrplatform.h
        src/Core/Log.cpp include/MiraEngine/Core/Log.hpp
        include/MiraEngine/Core/EditorLog.hpp
        include/MiraEngine/ECS/Components.hpp
        src/ECS/World.cpp include/MiraEngine/ECS/World.hpp
        include/MiraEngine/ECS/Entity.hpp
        src/ECS/ECSInternal.hpp
        src/ECS/SubscriptionManager.cpp src/ECS/SubscriptionManager.hpp
        src/VFS/VirtualFileSystem.cpp include/MiraEngine/VFS/VirtualFileSystem.hpp
        include/MiraEngine/Core/CmdLineHandler.hpp
        src/Core/CmdLineHandler.cpp
        src/Engine.cpp include/MiraEngine/Engine.hpp
        src/Application.cpp include/MiraEngine/Application.hpp
)

set_target_properties(
        MiraEngine PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS ON
)

target_include_directories(
        MiraEngine
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/MiraEngine
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/glad/include
)

target_link_libraries(
        MiraEngine PRIVATE MiraExternal
)

if (WIN32)
    target_compile_definitions(MiraEngine PUBLIC MIRA_PLATFORM_WINDOWS)
    target_compile_definitions(MiraEngine PRIVATE MIRA_BUILD_DLL)
elseif (UNIX AND NOT APPLE)
    target_compile_definitions(MiraEngine PUBLIC MIRA_PLATFORM_LINUX)
elseif (APPLE)
    target_compile_definitions(MiraEngine PUBLIC MIRA_PLATFORM_MACOS)
endif ()