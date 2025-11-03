cmake_minimum_required(VERSION 3.16)

project(QtCalculator)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

set(SOURCES
    src/main.cpp
    src/calculator.cpp
)

set(HEADERS
    src/calculator.h
)

set(UI_FILES
    src/calculator.ui
)

# Use CMake's automatic moc/uic handling with Qt6
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

add_executable(QtCalculator ${SOURCES} ${HEADERS} ${UI_FILES})

target_link_libraries(QtCalculator PRIVATE Qt6::Widgets)