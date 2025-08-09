find_package(Qt6 REQUIRED COMPONENTS Core Widgets OpenGL OpenGLWidgets)


add_executable(
        Launcher
        resources.qrc
        src/Main.cpp
        src/MainWindow.cpp
        src/MainWindow.hpp
        src/Titlebar.cpp
        src/Titlebar.hpp
)

target_link_libraries(
        Launcher PRIVATE
        MiraEngine
        Qt6::Core
        Qt6::Widgets
)

target_include_directories(
        Launcher PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/../MiraEngine/include
)

set_target_properties(
        Launcher PROPERTIES
        AUTOUIC ON
        AUTOMOC ON
        AUTORCC ON
)

if(MSVC)
    target_compile_features(Launcher PUBLIC cxx_std_23)
    target_compile_options(Launcher PRIVATE /Zc:__cplusplus)
endif()

if(WIN32)
    add_custom_command(
            TARGET Launcher POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:MiraEngine>"
            "$<TARGET_FILE_DIR:Launcher>"
            COMMENT "Copying MiraEngine.dll to launcher directory"
    )
endif()


