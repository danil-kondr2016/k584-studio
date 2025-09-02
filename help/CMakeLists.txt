cmake_minimum_required(VERSION 3.25)
option(BUILD_HELP "Build K584 Studio help" ON)

if (BUILD_HELP)
    find_program(ASCIIDOCTOR asciidoctor)
    if (NOT ASCIIDOCTOR)
        message(WARNING "AsciiDoctor not found, skipping building help")
        return()
    endif()

    set(DOC_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    set(DOC_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(DOC_MAIN_FILE ${DOC_SOURCE_DIR}/index.adoc)

    file(GLOB_RECURSE DOC_FILES ${DOC_SOURCE_DIR}/*.adoc)
    file(GLOB_RECURSE DOC_IMAGES 
        RELATIVE ${DOC_SOURCE_DIR}
        ${DOC_SOURCE_DIR}/images/*.png
        ${DOC_SOURCE_DIR}/images/*.gif
        ${DOC_SOURCE_DIR}/images/*.bmp
        ${DOC_SOURCE_DIR}/images/*.svg
    )

    foreach(f ${DOC_IMAGES})
        message(NOTICE "Found image: ${f}")
    endforeach()

    add_custom_command(
        OUTPUT ${DOC_OUTPUT_DIR}/index.html
        COMMAND ${ASCIIDOCTOR} -b html5
            -D ${DOC_OUTPUT_DIR}
            ${DOC_MAIN_FILE}
        DEPENDS ${DOC_FILES}
    )

    add_custom_target(docs ALL
        DEPENDS ${DOC_OUTPUT_DIR}/index.html
            ${DOC_IMAGES}
        COMMENT "Documentation target"
    )

    include(GNUInstallDirs)
    install(
        FILES ${DOC_OUTPUT_DIR}/index.html
        DESTINATION ${CMAKE_INSTALL_DOCDIR}
        COMPONENT k584help
    )
    install(
        DIRECTORY ${DOC_SOURCE_DIR}/images
        DESTINATION ${CMAKE_INSTALL_DOCDIR}
        COMPONENT k584help
        FILES_MATCHING 
            PATTERN "*.png" 
            PATTERN "*.bmp" 
            PATTERN "*.gif"
            PATTERN "*.svg"
    )
endif()
# vi: ts=4 sw=4 expandtab
