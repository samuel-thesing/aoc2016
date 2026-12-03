cmake_minimum_required(VERSION 3.25 FATAL_ERROR)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY
            "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

set(AOC_YEAR 2016)
set(NUM_DAYS 12)

project("aoc_${AOC_YEAR}"
    VERSION 1.0.0
    DESCRIPTION "Advent Of Code 2026"
    LANGUAGES CXX
)

include(FetchContent)

set(CMAKE_CXX_STANDARD 26)

set(WORKSPACE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(WORKSPACE_DEPS_DIR "${WORKSPACE_DIR}/deps/")
STRING(TOLOWER ${CMAKE_BUILD_TYPE} CMAKE_BUILD_TYPE_LOWER)
if (CMAKE_C_COMPILER STREQUAL "clang")
    set(WORKSPACE_BINARY_DIR "${WORKSPACE_DIR}/bin/clang-${CMAKE_BUILD_TYPE_LOWER}")
elseif (MSVC)
    set(WORKSPACE_BINARY_DIR "${WORKSPACE_DIR}/bin/msvc-${CMAKE_BUILD_TYPE_LOWER}")
else()
    set(WORKSPACE_BINARY_DIR "${WORKSPACE_DIR}/bin/${CMAKE_BUILD_TYPE_LOWER}")
endif()

# prevent installing to system directories.
set(CMAKE_INSTALL_PREFIX ${WORKSPACE_BINARY_DIR} CACHE INTERNAL "")

list(APPEND CMAKE_MODULE_PATH "${WORKSPACE_DIR}/cmake")
include(Utils)
include(Dependencies)

set(ALL_DAYS "")
foreach(DAY RANGE 1 ${NUM_DAYS})
    if (DAY LESS 10)
        set(AOC_DAY_NAME "0${DAY}")
    else()
        set(AOC_DAY_NAME "${DAY}")
    endif()
    set(DAY_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src/${AOC_DAY_NAME}")
    if(IS_DIRECTORY ${DAY_PATH})
        add_subdirectory("src/${AOC_DAY_NAME}")
    endif()
    list(APPEND ALL_DAYS "aoc${AOC_YEAR}_${AOC_DAY_NAME}_1")
    list(APPEND ALL_DAYS "aoc${AOC_YEAR}_${AOC_DAY_NAME}_2")
endforeach()

add_custom_target("build_all_days" DEPENDS ${ALL_DAYS})






