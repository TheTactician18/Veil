cmake_minimum_required(VERSION 3.20)

project(Veil
    VERSION 0.1.0
    DESCRIPTION "Privacy-focused peer-to-peer messenger"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

message(STATUS "Configuring Veil v${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")

# FTXUI dependency
include(FetchContent)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v7.0.3
)

FetchContent_MakeAvailable(ftxui)

# CLI application
add_executable(veil_client
    Client/CLI/main.cpp
)

# TUI application
add_executable(veil_tui
    Client/TUI/main.cpp
)

target_link_libraries(veil_tui
    PRIVATE ftxui::ftxui
)