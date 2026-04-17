cmake_minimum_required(VERSION 3.19)
project(PixelForge LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(PixelForge
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    canvas.h canvas.cpp
    canvaswidget.h canvaswidget.cpp
    drawpixelcommand.h drawpixelcommand.cpp
)

qt_add_translations(
    TARGETS PixelForge
    TS_FILES PixelForge_ru_RU.ts
)

target_link_libraries(PixelForge
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS PixelForge
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET PixelForge
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
