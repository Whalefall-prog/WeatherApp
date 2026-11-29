cmake_minimum_required(VERSION 3.19)
project(WeatherApp LANGUAGES CXX)
set(CMAKE_AUTORCC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network Charts)

qt_standard_project_setup()

qt_add_executable(WeatherApp
    WIN32 MACOSX_BUNDLE
    main.cpp
    weatherwidget.cpp
    weatherwidget.h
    weatherwidget.ui
    Icon.qrc
    weather_loading.h weather_loading.cpp
)

target_link_libraries(WeatherApp
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::Charts
)

install(TARGETS WeatherApp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET WeatherApp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
