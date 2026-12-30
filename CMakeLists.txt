cmake_minimum_required(VERSION 3.19)
project(BeatSphere LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(BeatSphere
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    song.h
    maxheap.h
    musiclibrary.h
    recommendationsystem.h
    MYPLAYLIST.h
    playlistmanager.h
)

set_target_properties(BeatSphere PROPERTIES AUTORCC ON)

target_sources(BeatSphere
    PRIVATE
        resources.qrc
)

target_link_libraries(BeatSphere
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS BeatSphere
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BeatSphere
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
