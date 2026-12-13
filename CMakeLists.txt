cmake_minimum_required(VERSION 3.16)
project(UNIDORMS VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Qt user interface: entry point, main window and designer form
set(UI_SOURCES
        ui/main.cpp
        ui/mainwindow.cpp
        ui/mainwindow.h
        ui/mainwindow.ui
)

# Application logic: domain model and data management
set(BACKEND_HEADERS
        backend/include/Person.h
        backend/include/Student.h
        backend/include/Employee.h
        backend/include/Account.h
        backend/include/AccountManager.h
        backend/include/University.h
        backend/include/Dormitory.h
        backend/include/Block.h
        backend/include/Room.h
        backend/include/Restaurant.h
        backend/include/RestaurantMenu.h
        backend/include/DataManager.h
        backend/include/Hash.h
        backend/include/timeutil.h
)

set(BACKEND_SOURCES
        backend/src/Person.cpp
        backend/src/Student.cpp
        backend/src/Employee.cpp
        backend/src/Account.cpp
        backend/src/AccountManager.cpp
        backend/src/University.cpp
        backend/src/Dormitory.cpp
        backend/src/Block.cpp
        backend/src/Room.cpp
        backend/src/Restaurant.cpp
        backend/src/RestaurantMenu.cpp
        backend/src/DataManager.cpp
        backend/src/Hash.cpp
        backend/src/timeutil.cpp
)

set(BACKEND_FILES
        ${BACKEND_HEADERS}
        ${BACKEND_SOURCES}
)

set(PROJECT_SOURCES
        ${UI_SOURCES}
        ${BACKEND_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(UNIDORMS
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET UNIDORMS APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(UNIDORMS SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(UNIDORMS
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(UNIDORMS PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_include_directories(UNIDORMS PRIVATE libs/ backend/include/ ui/)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.UNIDORMS)
endif()
set_target_properties(UNIDORMS PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS UNIDORMS
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(UNIDORMS)
endif()
