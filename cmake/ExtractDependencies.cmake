cmake_minimum_required(VERSION 3.25...4.3)

function(find_all_dependencies dep_output)
    if (NOT WIN32)
        return()
    endif()

    message(NOTICE "-- Looking for dependencies")
    if(DEFINED QT6_INSTALL_PREFIX)
        set(system_bin_dir "${QT6_INSTALL_PREFIX}/bin")
    elseif(DEFINED ENV{MSYSTEM_PREFIX})
        set(system_bin_dir "$ENV{MSYSTEM_PREFIX}/bin")
    elseif(DEFINED CMAKE_CXX_COMPILER)
        cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH system_bin_dir)
    elseif(DEFINED CMAKE_C_COMPILER)
        cmake_path(GET CMAKE_C_COMPILER PARENT_PATH system_bin_dir)
    else()
        message(WARNING "Failed to found system binary dir, using CMake directory")
        cmake_path(GET CMAKE_COMMAND PARENT_PATH system_bin_dir)
    endif()
    message(NOTICE "-- Binary directory: ${system_bin_dir}")

    file(GLOB_RECURSE executables
        "${CMAKE_INSTALL_PREFIX}/bin/*.exe"
        "${CMAKE_INSTALL_PREFIX}/*.exe"
    )

    file(GLOB_RECURSE libraries
        "${CMAKE_INSTALL_PREFIX}/bin/*.dll"
        "${CMAKE_INSTALL_PREFIX}/lib/*.dll"
        "${CMAKE_INSTALL_PREFIX}/libexec/*.dll"
        "${CMAKE_INSTALL_PREFIX}/share/*.dll"
        "${CMAKE_INSTALL_PREFIX}/plugins/*.dll"
    )

    file(GET_RUNTIME_DEPENDENCIES 
        RESOLVED_DEPENDENCIES_VAR dependencies
        UNRESOLVED_DEPENDENCIES_VAR unresolved_dependencies
        CONFLICTING_DEPENDENCIES_PREFIX conflicting
        EXECUTABLES ${executables}
        LIBRARIES ${libraries}
        DIRECTORIES ./bin ${system_bin_dir}
    )

    foreach(i IN LISTS dependencies)
        cmake_path(IS_PREFIX system_bin_dir "${i}" result)
        if (${result})
            message(NOTICE "-- Found dependency: ${i}")
            list(APPEND lop_dep_output "${i}")
        endif()
    endforeach()

    if(NOT lop_dep_output AND unresolved_dependencies)
        message(WARNING "There are some unresolved dependencies")
    endif()

    set(${dep_output} ${lop_dep_output} PARENT_SCOPE)
endfunction()
