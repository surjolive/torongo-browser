add_library(torongo_engine
    dom/DOM.cpp
    html/HTMLParser.cpp
    css/CSSParser.cpp
    security/URLPolicy.cpp
)

add_library(Torongo::Engine ALIAS torongo_engine)

target_include_directories(torongo_engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(torongo_engine PUBLIC cxx_std_20)
