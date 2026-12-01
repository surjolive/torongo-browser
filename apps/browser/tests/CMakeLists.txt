add_executable(torongo_browser_unit_tests
    EngineBridgeTests.cpp
)

target_include_directories(torongo_browser_unit_tests PRIVATE ../src)
target_sources(torongo_browser_unit_tests PRIVATE ../src/EngineBridge.cpp)
target_link_libraries(torongo_browser_unit_tests PRIVATE Qt6::Core Qt6::Gui)
set_target_properties(torongo_browser_unit_tests PROPERTIES AUTOMOC ON)

add_test(NAME torongo_browser_unit_tests COMMAND torongo_browser_unit_tests)
