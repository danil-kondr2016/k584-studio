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
        devices/computerrunner.h devices/computerrunner.cpp
        devices/computerrunnerqtimpl.h
        devices/readonlymemory.h devices/readonlymemory.cpp
        # Command decoder classes
        devices/commanddecoder.h
        devices/cpucommand.h devices/cpucommand.cpp
        devices/mpccommand.h devices/mpccommand.cpp
        devices/lmcommand.h  devices/lmcommand.cpp
        devices/btcommand.h  devices/btcommand.cpp
        devices/fullmicrocodeworddecoder.h
        devices/commandtree.h
        # Data models
        ui/computerstatemodel.h ui/computerstatemodel.cpp
        ui/devicecommandtreemodel.h ui/devicecommandtreemodel.cpp
        ui/computercodemodel.h ui/computercodemodel.cpp
        ui/computercodeitemdelegate.h ui/computercodeitemdelegate.cpp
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
        # IODevice abstraction
        data/iodevice.h
        data/qtiodevice.h
        # Exceptions
        data/invalidformaterror.h
        data/toobigfileerror.h
        # K584 serializer
        data/k584dataadapter.h data/k584dataadapter.cpp
        data/instruction.h
)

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
)

target_link_libraries(K584Studio PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)
target_link_libraries(K584Studio PRIVATE cbor)
target_link_libraries(K584Studio PRIVATE fmt::fmt)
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

if(UNIX AND NOT APPLE)
install(DIRECTORY icons/hicolor
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons
    COMPONENT k584app
)
install(FILES ru.danilakondr.K584Studio.desktop
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications
    COMPONENT k584app
)
install(FILES ru.danilakondr.K584Studio.xml
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/mime/packages
    COMPONENT k584app
)
endif()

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
elseif(LINUX)
cmake_host_system_information(RESULT distro_id QUERY DISTRIB_ID)
if(${distro_id} STREQUAL "ubuntu")
    set(distro_id "debian")
endif()
if(${distro_id} STREQUAL "linuxmint")
    set(distro_id "debian")
endif()
if(${distro_id} STREQUAL "debian")
    set(CPACK_GENERATOR DEB TGZ PARENT_SCOPE)
    set(CPACK_DEB_COMPONENT_INSTALL ON PARENT_SCOPE)
    set(CPACK_DEBIAN_K584APP_PACKAGE_NAME "k584-studio" PARENT_SCOPE)
    set(CPACK_DEBIAN_K584HELP_PACKAGE_NAME "k584-studio-doc" PARENT_SCOPE)
    set(CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS "libqt6core6t64 (>= 6.4.0), libqt6gui6 (>= 6.4.0), libqt6svg6 (>= 6.4.0), libqt6widgets6 (>= 6.4.0)" PARENT_SCOPE)
    set(CPACK_DEBIAN_K584APP_FILE_NAME DEB-DEFAULT PARENT_SCOPE)
    set(CPACK_DEBIAN_K584HELP_FILE_NAME DEB-DEFAULT PARENT_SCOPE)
endif()
if(${distro_id} STREQUAL "altlinux")
    set(CPACK_GENERATOR RPM TGZ PARENT_SCOPE)
    set(CPACK_RPM_COMPONENT_INSTALL ON PARENT_SCOPE)
    set(CPACK_RPM_MAIN_COMPONENT k584app PARENT_SCOPE)
    set(CPACK_RPM_K584APP_PACKAGE_NAME k584-studio PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_PACKAGE_NAME k584-studio-doc PARENT_SCOPE)
    set(CPACK_RPM_K584APP_PACKAGE_REQUIRES "libqt6-core >= 6.4.0, libqt6-gui >= 6.4.0, libqt6-svg >= 6.4.0, libqt6-widgets >= 6.4.0" PARENT_SCOPE)
    set(CPACK_RPM_K584APP_FILE_NAME RPM-DEFAULT PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_FILE_NAME RPM-DEFAULT PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_PACKAGE_ARCHITECTURE noarch PARENT_SCOPE)
endif()
if(${distro_id} STREQUAL "fedora")
    set(CPACK_GENERATOR RPM TGZ PARENT_SCOPE)
    set(CPACK_RPM_COMPONENT_INSTALL ON PARENT_SCOPE)
    set(CPACK_RPM_MAIN_COMPONENT k584app PARENT_SCOPE)
    set(CPACK_RPM_K584APP_PACKAGE_NAME k584-studio PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_PACKAGE_NAME k584-studio-doc PARENT_SCOPE)
    set(CPACK_RPM_K584APP_PACKAGE_REQUIRES "qt6-qtbase >= 6.4.0, qt6-qtsvg >= 6.4.0" PARENT_SCOPE)
    set(CPACK_RPM_K584APP_FILE_NAME RPM-DEFAULT PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_FILE_NAME RPM-DEFAULT PARENT_SCOPE)
    set(CPACK_RPM_K584HELP_PACKAGE_ARCHITECTURE noarch PARENT_SCOPE)
endif()
endif()

qt_finalize_executable(K584Studio)
