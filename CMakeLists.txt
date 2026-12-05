
cmake_minimum_required(VERSION 3.20)

project(QuickConvert
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable Qt automatic processing
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(QuickConvert
    src/main.cpp

    src/ui/MainWindow.h
    src/ui/MainWindow.cpp

    src/core/FileDetector.h
    src/core/FileDetector.cpp
)

target_link_libraries(QuickConvert
    PRIVATE Qt6::Widgets
)

target_include_directories(QuickConvert
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_options(QuickConvert
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
