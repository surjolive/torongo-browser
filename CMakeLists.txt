cmake_minimum_required(VERSION 3.24)

project(TorongoBrowser
    VERSION 0.1.0
    DESCRIPTION "TORONGO Browser and independent search ecosystem"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TORONGO_BUILD_BROWSER "Build the Torongo desktop browser" ON)
option(TORONGO_BUILD_TESTS "Build Torongo tests" ON)

add_subdirectory(engine)

if(TORONGO_BUILD_TESTS)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Test)
    add_subdirectory(apps/browser/tests)
    add_subdirectory(tests/engine)
endif()

if(TORONGO_BUILD_BROWSER)
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 WebEngineQuick Test)
    qt_standard_project_setup(REQUIRES 6.8)
    add_subdirectory(apps/browser)
endif()
