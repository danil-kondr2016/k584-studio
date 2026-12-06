set(PROJECT_SOURCES
        main.cpp
        # Types
        devices/codeword.h
        devices/namedvalue.h
        devices/objectid.h
        # Devices
        devices/device.h
        devices/cpu.h devices/cpu.cpp # Microprocessor unit
        devices/mpc.h devices/mpc.cpp # Microprogram controller
        devices/lm.h  devices/lm.cpp  # Logical muxer
        devices/bt.h  devices/bt.cpp  # Bus transceiver
        devices/register.h
        devices/singlepin.h
        devices/computer.h devices/computer.cpp
        devices/readonlymemory.h devices/readonlymemory.cpp
        devices/externalsystem.h devices/externalsystem.cpp
        # Command decoder classes
        devices/commanddecoder.h
        devices/cpucommand.h devices/cpucommand.cpp
        devices/mpccommand.h devices/mpccommand.cpp
        devices/lmcommand.h  devices/lmcommand.cpp
        devices/btcommand.h  devices/btcommand.cpp
        devices/fullmicrocodeworddecoder.h
        devices/commandtree.h
        # Command decoder utilities
        devices/format.h devices/format.cpp
        # Data models
        ui/computerstatemodel.h ui/computerstatemodel.cpp
        ui/devicecommandtreemodel.h ui/devicecommandtreemodel.cpp
        ui/computercodemodel.h ui/computercodemodel.cpp
        ui/computercodeitemdelegate.h ui/computercodeitemdelegate.cpp
        # Computer runner
        ui/computerrunner.h ui/computerrunner.cpp
        # Main window form
        ui/mainwindow.cpp
        ui/mainwindow.h
        ui/mainwindow.ui
        # Input dialog
        ui/inputdialog.h
        ui/inputdialog.cpp
        ui/inputdialog.ui
        # About dialog
        ui/aboutdialog.h
        ui/aboutdialog.cpp
        ui/aboutdialog.ui
        # Resources
        resources.qrc
        # Version
        version.h
        # Exceptions
        data/invalidformaterror.h
        data/toobigfileerror.h
        # K584 serializer
        data/k584dataadapter.h data/k584dataadapter.cpp
        data/instruction.h
)

set(MINIDOCX_THIRD_PARTY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/minidocx/3rdparty" CACHE PATH "3rdparty")
set(ZIP_DIR         "${MINIDOCX_THIRD_PARTY_DIR}/zip-0.2.1"         CACHE PATH "zip")
set(PUGIXML_DIR     "${MINIDOCX_THIRD_PARTY_DIR}/pugixml-1.13"      CACHE PATH "pugixml")

add_library(zip INTERFACE)
set_target_properties(zip PROPERTIES
  INTERFACE_INCLUDE_DIRECTORIES "${ZIP_DIR}"
  INTERFACE_SOURCES             "${ZIP_DIR}/zip.c"
)

add_library(pugixml INTERFACE)
set_target_properties(pugixml PROPERTIES
  INTERFACE_INCLUDE_DIRECTORIES "${PUGIXML_DIR}"
  INTERFACE_SOURCES             "${PUGIXML_DIR}/pugixml.cpp"
)

add_library(minidocx STATIC)
target_sources(minidocx PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/minidocx/src/minidocx.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/minidocx/src/minidocx.hpp")
target_include_directories(minidocx PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/minidocx/src")
target_link_libraries(minidocx PRIVATE zip pugixml)

configure_file(
  version.h.in
  ${CMAKE_CURRENT_BINARY_DIR}/version.h
  @ONLY
)
include_directories(${CMAKE_CURRENT_BINARY_DIR})

if (WIN32)
    list(APPEND PROJECT_SOURCES windows.rc)
endif()

qt_add_executable(K584Studio
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    data/k584wordexporter.h data/k584wordexporter.cpp
)

target_link_libraries(K584Studio PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)
target_link_libraries(K584Studio PRIVATE cbor)
target_link_libraries(K584Studio PRIVATE ${SIGC_LIBRARIES})
target_link_libraries(K584Studio PRIVATE minidocx)
target_include_directories(K584Studio PRIVATE ${SIGC_INCLUDE_DIRS})
target_include_directories(K584Studio PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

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
    COMPONENT k584app
)

if(APPLE)
    set(executable_path "$<TARGET_FILE_NAME:K584Studio>.app")
else()
    set(executable_path "$\\{QT_DEPLOY_BIN_DIR}/$<TARGET_FILE_NAME:K584Studio>")
endif()

if(WIN32)
if(${QT_VERSION} VERSION_GREATER_EQUAL 6.5.0)
    qt_generate_deploy_app_script(
        TARGET K584Studio
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
elseif(${QT_VERSION} VERSION_GREATER_EQUAL 6.3.0})
    qt_generate_deploy_app_script(
        TARGET K584Studio
        FILENAME_VARIABLE deploy_script
    )
endif()
install(SCRIPT ${deploy_script}
    COMPONENT k584app
)
install(CODE "
block(SCOPE_FOR VARIABLES)
	#    file(INSTALL \"${QT6_INSTALL_PREFIX}/${QT6_INSTALL_TRANSLATIONS}/qtbase_ru.qm\"
	#        DESTINATION \"$\{QT_DEPLOY_PREFIX}/$\{QT_DEPLOY_TRANSLATIONS_DIR}\")
    list(PREPEND CMAKE_MODULE_PATH \"${CMAKE_SOURCE_DIR}/cmake\")
    set(CMAKE_C_COMPILER \"${CMAKE_C_COMPILER}\")
    set(CMAKE_CXX_COMPILER \"${CMAKE_CXX_COMPILER}\")
    include(ExtractDependencies)
    find_all_dependencies(k584_dep)
    if(k584_dep)
        file(INSTALL $\{k584_dep} DESTINATION \"$\{QT_DEPLOY_PREFIX}/$\{QT_DEPLOY_BIN_DIR}\")
    endif()
endblock()
"
    COMPONENT k584app
)
endif()

qt_finalize_executable(K584Studio)
