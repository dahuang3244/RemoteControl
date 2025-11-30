cmake_minimum_required(VERSION 3.16)

project(RemoteControl_Client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    add_compile_definitions(WIN32_LEAN_AND_MEAN)
endif()

# Try to find Qt6, but make it optional for now
find_package(Qt6 COMPONENTS Core Gui Qml Quick QUIET)

if(Qt6_FOUND)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
    message(STATUS "Qt6 found, building with Qt support")
else()
    message(WARNING "Qt6 not found, building core library only")
endif()

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Infra
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Protocol
    ${CMAKE_CURRENT_SOURCE_DIR}/mvc/model
)

# Core library sources (no Qt dependency)
set(CORE_SOURCES
    include/Infra/Socket.cpp
    include/Infra/Packet.cpp
    include/Infra/Time.cpp
    mvc/model/NetworkModel.cpp
    mvc/model/FileSystemModel.cpp
    mvc/model/MoniterModel.cpp
    mvc/model/IOModel.cpp
)

set(CORE_HEADERS
    include/Infra/Socket.hpp
    include/Infra/Packet.hpp
    include/Infra/Config.hpp
    include/Infra/Logger.hpp
    include/Infra/ThreadPool.hpp
    include/Infra/Time.hpp
    mvc/model/Interface.h
    mvc/model/NetworkModel.h
    mvc/model/FileSystemModel.h
    mvc/model/MoniterModel.h
    mvc/model/IOModel.h
    Enities.h
)

# Build core library
add_library(RemoteControl_Core STATIC
    ${CORE_SOURCES}
    ${CORE_HEADERS}
)

target_link_libraries(RemoteControl_Core
    PUBLIC
    ws2_32
    windowscodecs
)

# Build Qt application if Qt is found
if(Qt6_FOUND)
    add_executable(RemoteControl_Client
        main.cpp
        main.qml
    )

    target_link_libraries(RemoteControl_Client
        PRIVATE
        RemoteControl_Core
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
    )

    # Copy main.qml to build directory
    configure_file(main.qml ${CMAKE_BINARY_DIR}/main.qml COPYONLY)
else()
    message(STATUS "Skipping Qt application build")
    message(STATUS "To build with Qt, install Qt6 and set CMAKE_PREFIX_PATH to Qt installation")
endif()

