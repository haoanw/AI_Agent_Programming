cmake_minimum_required(VERSION 3.5)

project(QtCalculator)

set(CMAKE_CXX_STANDARD 11)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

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

qt5_wrap_ui(UI_HEADERS ${UI_FILES})
qt5_wrap_cpp(MOC_HEADERS ${HEADERS})

add_executable(QtCalculator ${SOURCES} ${HEADERS} ${UI_HEADERS} ${MOC_HEADERS})

target_link_libraries(QtCalculator Qt5::Widgets)