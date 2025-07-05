cmake_minimum_required(VERSION 3.16)

project(K584Studio VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Svg)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg)

set(PROJECT_SOURCES
        main.cpp
        # Types
        codeword.h
        namedvalue.h
        objectid.h
        # Devices
        device.h
        cpu.h cpu.cpp # Microprocessor unit
        mpc.h mpc.cpp # Microprogram controller
        lm.h  lm.cpp  # Logical muxer
        bt.h  bt.cpp  # Bus transceiver
        register.h
        singlepin.h
        computer.h computer.cpp
        readonlymemory.h readonlymemory.cpp
        # Command decoder classes
        commanddecoder.h
        cpucommand.h cpucommand.cpp
        mpccommand.h mpccommand.cpp
        lmcommand.h  lmcommand.cpp
        btcommand.h  btcommand.cpp
        fullmicrocodeworddecoder.h fullmicrocodeworddecoder.cpp
        commandtree.h
        # Data models
        computerstatemodel.h computerstatemodel.cpp
        devicecommandtreemodel.h devicecommandtreemodel.cpp
        computercodemodel.h computercodemodel.cpp
        computercodeitemdelegate.h computercodeitemdelegate.cpp
        # Main window form
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        # Input dialog
        inputdialog.h
        inputdialog.cpp
        inputdialog.ui
        # About dialog
        aboutdialog.h
        aboutdialog.cpp
        aboutdialog.ui
        # Resources
        resources.qrc
        # Version
        version.h
        # Exceptions
        invalidformaterror.h
        # K584 serializer
        k584dataadapter.h k584dataadapter.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(K584Studio
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET K584Studio APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(K584Studio SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(K584Studio
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(K584Studio PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER ru.danilakondr.K584Studio)
endif()
set_target_properties(K584Studio PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS K584Studio
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(K584Studio)
endif()
