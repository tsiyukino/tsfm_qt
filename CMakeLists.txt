cmake_minimum_required(VERSION 3.16)

project(TSFM VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml Gui QuickEffects)

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/datastructures.cpp
    src/databasemanager.cpp
    src/projecttype.cpp
    src/projectmanager.cpp
)

set(HEADERS
    include/datastructures.h
    include/databasemanager.h
    include/projecttype.h
    include/projectmanager.h
)

set(QML_FILES
    qml/main.qml
    qml/Sidebar.qml
    qml/NavButton.qml
    qml/CustomButton.qml
    qml/GameCard.qml
    qml/GameDialog.qml
    qml/HomeView.qml
    qml/ProjectsView.qml
    qml/ManagerView.qml
    qml/TagsView.qml
    qml/SettingsView.qml
    qml/ProjectCard.qml
    qml/ProjectDialog.qml
    qml/CategoryTree.qml
    qml/FileList.qml
    qml/FileItem.qml
    qml/FileDetailsPanel.qml
)

set(RESOURCES
    resources/resources.qrc
)

qt_add_executable(TSFM
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES}
)

qt_add_qml_module(TSFM
    URI TSFM
    VERSION 1.0
    QML_FILES ${QML_FILES}
)

target_link_libraries(TSFM PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Qml
    Qt6::Gui
    Qt6::QuickEffects
)

if(WIN32)
    # Disabled for debugging - re-enable for release
    # set_target_properties(TSFM PROPERTIES
    #     WIN32_EXECUTABLE TRUE
    # )
endif()
