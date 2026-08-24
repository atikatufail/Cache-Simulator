cmake_minimum_required(VERSION 3.16)
project(CacheSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(CacheSimulator
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    cache.cpp
    cache.h
    cacheline.h
    traceparser.cpp
    traceparser.h
)

target_link_libraries(CacheSimulator PRIVATE Qt6::Widgets)
