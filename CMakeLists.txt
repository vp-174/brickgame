cmake_minimum_required(VERSION 3.16)

project(brick_game VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# check for static Qt6 path
if(DEFINED ENV{QT6_STATIC_DIR})
    set(QT6_STATIC_DIR $ENV{QT6_STATIC_DIR})
else()
    set(QT6_STATIC_DIR /opt/Qt/6.9.0/static)
endif()
if(EXISTS ${QT6_STATIC_DIR}/lib/cmake/Qt6/Qt6Config.cmake)
    set(CMAKE_PREFIX_PATH ${QT6_STATIC_DIR} ${CMAKE_PREFIX_PATH})
    set(QT6_IS_STATIC TRUE)
    message(STATUS "Using static Qt6 at ${QT6_STATIC_DIR}")
else()
    set(QT6_IS_STATIC FALSE)
    message(STATUS "Using system/dynamic Qt6")
endif()

find_package(Qt6 6.4 REQUIRED COMPONENTS Quick Multimedia QmlTools)

qt_standard_project_setup(REQUIRES 6.5)

# platform detection
if(WIN32)
    set(IS_WINDOWS TRUE)
else()
    set(IS_WINDOWS FALSE)
endif()

# ======== DESKTOP (Qt) ========

qt_add_executable(appbrick_game_desktop_view main.cpp)

target_compile_definitions(appbrick_game_desktop_view PRIVATE GUI)

qt_add_qml_module(appbrick_game_desktop_view
    URI brick_game_desktop_view
    VERSION 1.0
    QML_FILES Main.qml
    SOURCES
        main.h
        brick_game/brick_game_fsm/brick_game_fsm.h
        brick_game/tetris/tetris_model.h
        brick_game/tetris/tetris_model.cpp
        brick_game/snake/snake_model.h
        brick_game/snake/snake_model.cpp
        controller/tetris_controller.h
        controller/snake_controller.h
        gui/desktop/brick_game_desktop_view.h
        gui/desktop/brick_game_desktop_view.cpp
    RESOURCES
        fonts/bender-bold.otf
        images/back.png
        images/gem_green.png
        images/gem_blue.png
        sound/fight.wav
        sound/rotation.wav
        sound/harddroppetite.wav
        sound/buzzsaw2.wav
)

if(IS_WINDOWS)
    qt_import_qml_plugins(appbrick_game_desktop_view)
    target_link_options(appbrick_game_desktop_view PRIVATE
        "SHELL:-Wl,--allow-multiple-definition"
        -static-libgcc -static-libstdc++ -static
    )
else()
    target_link_options(appbrick_game_desktop_view PRIVATE
        -static-libgcc -static-libstdc++
    )
    if(QT6_IS_STATIC)
        # static Qt6 libs, system libs (glib, pulse, X11, ICU, etc.) stay dynamic
        qt_import_qml_plugins(appbrick_game_desktop_view)
        qt_import_plugins(appbrick_game_desktop_view INCLUDE Qt6::QXcbIntegrationPlugin)
    endif()
endif()

set_target_properties(appbrick_game_desktop_view PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appbrick_game_desktop_view
    PRIVATE Qt6::Quick
    PRIVATE Qt6::Multimedia
)

if(IS_WINDOWS)
    target_link_libraries(appbrick_game_desktop_view
        PRIVATE Qt6::qtquickcontrols2windowsstyleplugin
        PRIVATE Qt6::qtquickcontrols2windowsstyleimplplugin
    )
endif()

# ======== CLI (ncurses) ========

add_executable(appbrick_game_console_view
    main.cpp
    main.h
    brick_game/brick_game_fsm/brick_game_fsm.h
    brick_game/tetris/tetris_model.h
    brick_game/tetris/tetris_model.cpp
    brick_game/snake/snake_model.h
    brick_game/snake/snake_model.cpp
    controller/tetris_controller.h
    controller/snake_controller.h
    gui/cli/brick_game_cli_view.h
    gui/cli/brick_game_cli_view.cpp
)

target_compile_definitions(appbrick_game_console_view PRIVATE CLI)

if(IS_WINDOWS)
    target_compile_definitions(appbrick_game_console_view PRIVATE NCURSES_STATIC)
    target_include_directories(appbrick_game_console_view PRIVATE
        "c:/mingw64/opt/include"
        "c:/mingw64/opt/include/ncursesw"
    )
    target_link_libraries(appbrick_game_console_view PRIVATE "c:/mingw64/opt/lib/libncursesw.a")
    target_link_options(appbrick_game_console_view PRIVATE -static-libgcc -static-libstdc++ -static)
else()
    set(CMAKE_FIND_LIBRARY_SUFFIXES .a)
    find_library(NCURSES_STATIC_LIB ncurses PATHS /usr/lib/x86_64-linux-gnu NO_DEFAULT_PATH)
    find_library(TINFO_STATIC_LIB tinfo PATHS /usr/lib/x86_64-linux-gnu NO_DEFAULT_PATH)
    unset(CMAKE_FIND_LIBRARY_SUFFIXES)
    target_include_directories(appbrick_game_console_view PRIVATE /usr/include)
    target_link_libraries(appbrick_game_console_view PRIVATE
        ${NCURSES_STATIC_LIB} ${TINFO_STATIC_LIB}
    )
    target_link_options(appbrick_game_console_view PRIVATE
        -static-libgcc -static-libstdc++ -static
    )
endif()

include(GNUInstallDirs)
install(TARGETS appbrick_game_desktop_view
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(TARGETS appbrick_game_console_view
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
