cmake_minimum_required(VERSION 3.21)
cmake_policy(CMP0207 4.3)

project(K584Studio VERSION 1.0.6 LANGUAGES CXX)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_compile_options ("-Wall" "-Wextra")

set(PROJECT_FULL_VERSION "${PROJECT_VERSION}")

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CPACK_PACKAGE_VENDOR "Danila A. Kondratenko")
set(CPACK_PACKAGE_CONTACT "Danila A. Kondratenko <dan.kondratenko2013@ya.ru>")

add_definitions(-DQT_NO_KEYWORDS)
find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets Svg)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CBOR REQUIRED libcbor>=0.8)
find_package(fmt 9 REQUIRED)

add_subdirectory(src)
add_subdirectory(help)

# CPack configuration
set(CPACK_PACKAGE_VERSION ${PROJECT_FULL_VERSION})
set(CPACK_SOURCE_GENERATOR TXZ TGZ ZIP)
set(CPACK_SOURCE_IGNORE_FILES "\\\\.git/" build/ ".*~$")
set(CPACK_VERBATIM_VARIABLES ON)

include(CPackComponent)
cpack_add_component(k584app DISPLAY_NAME "K584 Studio" REQUIRED)
cpack_add_component(k584help DISPLAY_NAME "K584 Studio help")

if(UNIX AND NOT APPLE)
install(DIRECTORY packaging/linux/icons/hicolor
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons
    COMPONENT k584app
)
install(FILES packaging/linux/ru.danilakondr.K584Studio.desktop
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications
    COMPONENT k584app
)
install(FILES packaging/linux/ru.danilakondr.K584Studio.xml
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/mime/packages
    COMPONENT k584app
)
endif()

if(LINUX)
  cmake_host_system_information(RESULT distro_id QUERY DISTRIB_ID)
  if(${distro_id} STREQUAL "ubuntu")
    set(distro_id "debian")
  endif()
  if(${distro_id} STREQUAL "linuxmint")
    set(distro_id "debian")
  endif()

  set(CPACK_PACKAGE_NAME "k584-studio")

  set(CPACK_DEB_COMPONENT_INSTALL ON)
  set(CPACK_DEBIAN_K584APP_PACKAGE_NAME "k584-studio")
  set(CPACK_DEBIAN_K584HELP_PACKAGE_NAME "k584-studio-doc")
  set(CPACK_DEBIAN_K584APP_FILE_NAME DEB-DEFAULT)
  set(CPACK_DEBIAN_K584HELP_FILE_NAME DEB-DEFAULT)

  set(CPACK_RPM_COMPONENT_INSTALL ON)
  set(CPACK_RPM_MAIN_COMPONENT k584app)
  set(CPACK_RPM_K584APP_PACKAGE_NAME "k584-studio")
  set(CPACK_RPM_K584HELP_PACKAGE_NAME "k584-studio-doc")
  set(CPACK_RPM_K584APP_FILE_NAME RPM-DEFAULT)
  set(CPACK_RPM_K584HELP_FILE_NAME RPM-DEFAULT)
  set(CPACK_RPM_K584HELP_PACKAGE_ARCHITECTURE noarch)

  if(${distro_id} STREQUAL "debian")
    set(CPACK_GENERATOR DEB TGZ)
    set(CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS "libqt6core6 (>= 6.4.0), libqt6gui6 (>= 6.4.0), libqt6svg6 (>= 6.4.0), libqt6widgets6 (>= 6.4.0)")

    if(CBOR_VERSION VERSION_GREATER_EQUAL 0.12)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libcbor0.12")
    elseif(CBOR_VERSION VERSION_GREATER_EQUAL 0.11)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libcbor0.11")
    elseif(CBOR_VERSION VERSION_GREATER_EQUAL 0.10)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libcbor0.10")
    elseif(CBOR_VERSION VERSION_GREATER_EQUAL 0.9)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libcbor0.9")
    else()
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libcbor0.8")
    endif()

    if(fmt_VERSION VERSION_GREATER_EQUAL 12)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libfmt12")
    elseif(fmt_VERSION VERSION_GREATER_EQUAL 11)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libfmt11")
    elseif(fmt_VERSION VERSION_GREATER_EQUAL 10)
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libfmt10")
    else()
      string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", libfmt9")
    endif()
      
    string(APPEND CPACK_DEBIAN_K584APP_PACKAGE_DEPENDS ", k584-studio-doc")
  endif()
  if(${distro_id} STREQUAL "altlinux")
    set(CPACK_GENERATOR RPM TGZ)
    set(CPACK_RPM_K584APP_PACKAGE_REQUIRES_POST "k584-studio-doc")
  endif()
  if(${distro_id} STREQUAL "fedora")
    set(CPACK_GENERATOR RPM TGZ)
    set(CPACK_RPM_K584APP_PACKAGE_REQUIRES_POST "k584-studio-doc")
  endif()

  cmake_host_system_information(RESULT distro_id QUERY DISTRIB_ID)
  cmake_host_system_information(RESULT distro_version QUERY DISTRIB_VERSION_ID)

  string(REPLACE "-" "~" CPACK_DEBIAN_PACKAGE_VERSION "${CPACK_PACKAGE_VERSION}")
  set(CPACK_DEBIAN_PACKAGE_RELEASE "1~${distro_id}${distro_version}")

  string(REPLACE "-" "~" CPACK_RPM_PACKAGE_VERSION "${CPACK_PACKAGE_VERSION}")
  set(CPACK_RPM_PACKAGE_RELEASE "1~${distro_id}${distro_version}")

  string(REPLACE "-" "~" CPACK_ARCHIVE_PACKAGE_VERSION "${CPACK_PACKAGE_VERSION}")
  string(JOIN "-" CPACK_ARCHIVE_FILE_NAME "${CPACK_PACKAGE_NAME}" "${CPACK_PACKAGE_VERSION}" "${distro_id}" "${distro_version}")
elseif(WIN32)
  set(CPACK_GENERATOR NSIS ZIP)
  set(CPACK_MONOLITHIC_INSTALL TRUE)
  set(CPACK_NSIS_PACKAGE_NAME "K584 Studio")
  set(CPACK_NSIS_DISPLAY_NAME "K584 Studio")
  set(CPACK_PACKAGE_INSTALL_DIRECTORY "K584 Studio")
  set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/gpl-3.0.rtf")
  set(CPACK_CREATE_DESKTOP_LINKS K584Studio)
  set(CPACK_PACKAGE_EXECUTABLES K584Studio "K584 Studio")
  set(CPACK_NSIS_INSTALLED_ICON_NAME "${CMAKE_INSTALL_BINDIR}\\\\K584Studio.exe")
  set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
     WriteRegStr HKCR '.k584' '' 'K584StudioMicrocode'
     WriteRegStr HKCR 'K584StudioMicrocode' '' 'Микрокод K584 Studio'
     WriteRegStr HKCR 'K584StudioMicrocode\\shell' '' 'open'
     WriteRegStr HKCR 'K584StudioMicrocode\\DefaultIcon' \\
                      '' '$INSTDIR\\${CMAKE_INSTALL_BINDIR}\\K584Studio.exe,0'
     WriteRegStr HKCR 'K584StudioMicrocode\\shell\\open\\command' \\
                      '' '$INSTDIR\\${CMAKE_INSTALL_BINDIR}\\K584Studio.exe \"%1\"'
     WriteRegStr HKCR 'K584StudioMicrocode\\shell\\edit' \\
                      '' 'Редактировать микрокод'
     WriteRegStr HKCR 'K584StudioMicrocode\\shell\\edit\\command' \\
                      '' '$INSTDIR\\${CMAKE_INSTALL_BINDIR}\\K584Studio.exe \"%1\"'
     System::Call \\
       'Shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
     ")
  set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
     DeleteRegKey HKCR '.k584'
     DeleteRegKey HKCR 'K584StudioMicrocode'
     System::Call \\
       'Shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
     ")
endif()

include(CPack)
