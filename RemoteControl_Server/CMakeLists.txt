cmake_minimum_required(VERSION 3.16)

project(RemoteControl_Server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies
find_package(OpenCV REQUIRED)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/pch
    ${CMAKE_CURRENT_SOURCE_DIR}/include/network
    ${CMAKE_CURRENT_SOURCE_DIR}/include/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core
)

# Source files
set(SOURCES
    src/RemoteControl_server.cpp
    src/pch/pch.cpp
    src/network/ServerSocket.cpp
    src/network/CommandDispatcher.cpp
    src/network/ServerRunner.cpp
    src/core/LockMachine.cpp
)

# Executable
add_executable(RemoteControl_Server ${SOURCES})

# Link libraries
target_link_libraries(RemoteControl_Server
    PRIVATE
    ws2_32
    gdiplus
    user32
    ${OpenCV_LIBS}
)
