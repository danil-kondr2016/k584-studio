cmake_minimum_required(VERSION 3.16)

project(K584Studio VERSION 1.0.0 LANGUAGES CXX)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_compile_options ("-Wall" "-Wextra")

set(PROJECT_FULL_VERSION "${PROJECT_VERSION}-beta.19")

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CPACK_PACKAGE_VENDOR "Danila A. Kondratenko")
set(CPACK_PACKAGE_CONTACT "Danila A. Kondratenko <dan.kondratenko2013@ya.ru>")

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets Svg)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CBOR REQUIRED libcbor)
find_package(fmt)

add_subdirectory(src)
add_subdirectory(help)

set(CPACK_SOURCE_GENERATOR TXZ TGZ ZIP)
set(CPACK_SOURCE_IGNORE_FILES "\\\\.git/" build/ ".*~$")
set(CPACK_VERBATIM_VARIABLES ON)
include(CPack)
