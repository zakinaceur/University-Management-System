cmake_minimum_required(VERSION 3.21)
project(UNIDORMS VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Svg LinguistTools)

# Qt user interface (everything except the entry point)
set(UI_FILES
        ui/AppStyle.cpp
        ui/AppStyle.h
        ui/Icons.cpp
        ui/Icons.h
        ui/Language.cpp
        ui/Language.h
        ui/LoginWindow.cpp
        ui/LoginWindow.h
        ui/mainwindow.cpp
        ui/mainwindow.h
        ui/dialogs/Dialogs.cpp
        ui/dialogs/Dialogs.h
        ui/dialogs/StudentDialog.cpp
        ui/dialogs/StudentDialog.h
        ui/pages/DashboardPage.cpp
        ui/pages/DashboardPage.h
        ui/pages/DormitoriesPage.cpp
        ui/pages/DormitoriesPage.h
        ui/pages/DormitoryForms.cpp
        ui/pages/DormitoryForms.h
        ui/pages/MealCard.cpp
        ui/pages/MealCard.h
        ui/pages/Page.cpp
        ui/pages/Page.h
        ui/pages/RestaurantPage.cpp
        ui/pages/RestaurantPage.h
        ui/pages/RoomsPage.cpp
        ui/pages/RoomsPage.h
        ui/pages/RoomsView.cpp
        ui/pages/RoomsView.h
        ui/pages/StudentsPage.cpp
        ui/pages/StudentsPage.h
        ui/panels/Panels.cpp
        ui/panels/Panels.h
        ui/services/DataService.cpp
        ui/services/DataService.h
        ui/services/SeedData.cpp
        ui/services/SeedData.h
        ui/widgets/Avatar.cpp
        ui/widgets/Avatar.h
        ui/widgets/CardTable.cpp
        ui/widgets/CardTable.h
        ui/widgets/Charts.cpp
        ui/widgets/Charts.h
        ui/widgets/Controls.cpp
        ui/widgets/Controls.h
        ui/widgets/DateField.cpp
    ui/widgets/FitBox.cpp
        ui/widgets/DateField.h
        ui/widgets/Overlay.cpp
        ui/widgets/Overlay.h
        ui/widgets/Sidebar.cpp
        ui/widgets/Sidebar.h
        ui/widgets/Toast.cpp
        ui/widgets/Toast.h
        ui/widgets/ToggleSwitch.cpp
        ui/widgets/ToggleSwitch.h
        ui/widgets/TopBar.cpp
        ui/widgets/TopBar.h
        ui/PageId.h
        ui/Theme.h
        resources/resources.qrc
)

# Application logic: domain model and data management
set(BACKEND_FILES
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

# Shared by the application and the tests
add_library(unidorms_core OBJECT ${UI_FILES} ${BACKEND_FILES})
target_include_directories(unidorms_core PUBLIC libs/ backend/include/ ui/)
target_link_libraries(unidorms_core PUBLIC Qt6::Widgets Qt6::Svg)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(unidorms_core PUBLIC -Wall -Wextra -Wpedantic)
endif()

# French and Arabic. After changing text, refresh the .ts files with
# lupdate ui -locations none -ts resources/i18n/unidorms_fr.ts resources/i18n/unidorms_ar.ts
set(TS_FILES resources/i18n/unidorms_fr.ts resources/i18n/unidorms_ar.ts)
set_source_files_properties(${TS_FILES} PROPERTIES
    OUTPUT_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/i18n)
qt_add_lrelease(unidorms_core TS_FILES ${TS_FILES} QM_FILES_OUTPUT_VARIABLE QM_FILES)
qt_add_resources(unidorms_core i18n
    PREFIX /i18n
    BASE ${CMAKE_CURRENT_BINARY_DIR}/i18n
    FILES ${QM_FILES})

qt_add_executable(UNIDORMS ui/main.cpp)
target_link_libraries(UNIDORMS PRIVATE unidorms_core)
set_target_properties(UNIDORMS PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(tst_shell tests/tst_shell.cpp)
    target_link_libraries(tst_shell PRIVATE unidorms_core Qt6::Test)
    add_test(NAME shell COMMAND tst_shell)
endif()

include(GNUInstallDirs)
install(TARGETS UNIDORMS
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
