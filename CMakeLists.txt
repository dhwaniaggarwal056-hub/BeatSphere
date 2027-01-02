cmake_minimum_required(VERSION 3.19)
project(BeatSphere LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()
set(CMAKE_AUTORCC ON)

qt_add_executable(BeatSphere
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    resources.qrc
    song.h
    musiclibrary.h
    MYplaylist.h
    playlistmanager.h
    recommendationsystem.h
    maxheap.h
)

target_link_libraries(BeatSphere PRIVATE Qt6::Core Qt6::Widgets)

include(GNUInstallDirs)
install(TARGETS BeatSphere
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
qt_generate_deploy_app_script(
    TARGET BeatSphere
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

