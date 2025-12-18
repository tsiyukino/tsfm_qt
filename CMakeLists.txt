cmake_minimum_required(VERSION 3.16)

project(TSFM VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/datastructures.cpp
    src/databasemanager.cpp
    src/projecttype.cpp
    src/mainwindow.cpp
    src/sidebarwidget.cpp
    src/homeview.cpp
    src/projectsview.cpp
    src/projectdialog.cpp
    src/managerview.cpp
)

# Header files
set(HEADERS
    include/datastructures.h
    include/databasemanager.h
    include/projecttype.h
    include/mainwindow.h
    include/sidebarwidget.h
    include/homeview.h
    include/projectsview.h
    include/projectdialog.h
    include/managerview.h
    include/views.h
)

# Resource files
set(RESOURCES
    resources/resources.qrc
)

# Create executable
add_executable(TSFM
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES}
)

target_link_libraries(TSFM
    Qt6::Core
    Qt6::Widgets
)

# Windows-specific settings
if(WIN32)
    set_target_properties(TSFM PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
