cmake_minimum_required(VERSION 3.24)

set(BROWSER_SOURCES
    src/main.cpp
    src/EngineBridge.cpp
)

set(BROWSER_HEADERS
    src/EngineBridge.h
)

qt_add_executable(TorongoBrowser
    ${BROWSER_SOURCES}
    ${BROWSER_HEADERS}
)

qt_add_qml_module(TorongoBrowser
    URI Torongo
    VERSION 1.0
    QML_FILES
        qml/Main.qml
    RESOURCES
        resources/assets.qrc
)

target_include_directories(TorongoBrowser PRIVATE src)
target_link_libraries(TorongoBrowser PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::WebEngineQuick
)

set_target_properties(TorongoBrowser PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
