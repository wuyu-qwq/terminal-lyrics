cmake_minimum_required(VERSION 3.16...3.24)
project(WebsocketExample LANGUAGES CXX)

include(FetchContent)

# The local ws:// example needs neither TLS nor zlib compression.
set(USE_TLS OFF)
set(USE_ZLIB OFF)
set(IXWEBSOCKET_INSTALL OFF)
FetchContent_Declare(
    ixwebsocket
    URL https://codeload.github.com/machinezone/IXWebSocket/tar.gz/refs/tags/v13.0.0
    URL_HASH SHA256=39620f5b7f85f806e8189cffde9c3ffbb37f8374fccf57d3e5aaced929690ea3
)
FetchContent_MakeAvailable(ixwebsocket)

add_executable(terminal-lyrics 
    lite.cpp
    tinyxml2/tinyxml2.cpp
)
target_compile_features(terminal-lyrics PRIVATE cxx_std_17)
target_link_libraries(terminal-lyrics PRIVATE ixwebsocket::ixwebsocket)

if(EXISTS "${PROJECT_SOURCE_DIR}/test.ttml")
    add_custom_target(run ALL
        COMMAND $<TARGET_FILE:terminal-lyrics> test.ttml
        DEPENDS terminal-lyrics
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        COMMENT "Running terminal-lyrics..."
        USES_TERMINAL
        VERBATIM
    )
endif()