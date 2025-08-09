find_package(Qt6 REQUIRED COMPONENTS Core Widgets OpenGL OpenGLWidgets)

add_executable(
        MiraEditor
        src/Main.cpp
        src/MiraWidget.cpp
        src/MiraWidget.hpp
        src/MiraEditorWindow.cpp
        src/MiraEditorWindow.hpp
        src/ConsoleWidget.cpp
        src/ConsoleWidget.hpp
)

target_link_libraries(
        MiraEditor PRIVATE
        MiraEngine
        Qt6::Widgets
        Qt6::Core
        Qt6::OpenGL
        Qt6::OpenGLWidgets
)

target_include_directories(
        MiraEditor PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/../MiraEngine/include
)

set_target_properties(
        MiraEditor PROPERTIES
        AUTOUIC ON
        AUTOMOC ON
        AUTORCC ON
)

if(MSVC)
    target_compile_features(MiraEditor PUBLIC cxx_std_23)
    target_compile_options(MiraEditor PRIVATE /Zc:__cplusplus)
endif()

if(WIN32)
    add_custom_command(
            TARGET MiraEditor POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:MiraEngine>"
            "$<TARGET_FILE_DIR:MiraEditor>"
            COMMENT "Copying MiraEngine.dll to editor directory"
    )
endif()


