cmake_minimum_required(VERSION 3.14)

# The version lives here only; ReleaseNotes.md (repository root) documents each release.
project(CppTools VERSION 0.2.0.0 LANGUAGES CXX)

# True when CppTools is built on its own, false when it is pulled in by
# another project (add_subdirectory or FetchContent).
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(CPPTOOLS_IS_TOP_LEVEL ON)
else()
    set(CPPTOOLS_IS_TOP_LEVEL OFF)
endif()

option(CPPTOOLS_BUILD_TESTS "Build the CppTools unit tests" ${CPPTOOLS_IS_TOP_LEVEL})
option(CPPTOOLS_BUILD_EXAMPLES "Build (and test) the tutorial examples in ../Docs/tutorial" ${CPPTOOLS_IS_TOP_LEVEL})

find_package(Threads REQUIRED)

#
# Library: static by default, shared with -DBUILD_SHARED_LIBS=ON
#

file(GLOB CPPTOOLS_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cpp")

add_library(cpptools ${CPPTOOLS_SOURCES})
add_library(cpptools::cpptools ALIAS cpptools)

set(CPPTOOLS_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")
target_include_directories(cpptools PUBLIC
    "${CPPTOOLS_INCLUDE_DIR}"
    "${CPPTOOLS_INCLUDE_DIR}/console"
    "${CPPTOOLS_INCLUDE_DIR}/csv"
    "${CPPTOOLS_INCLUDE_DIR}/utils"
    "${CPPTOOLS_INCLUDE_DIR}/unity"
    "${CPPTOOLS_INCLUDE_DIR}/thread"
    "${CPPTOOLS_INCLUDE_DIR}/tlog")

# Consumers need at least C++11; they may use a newer standard.
target_compile_features(cpptools PUBLIC cxx_std_11)
set_target_properties(cpptools PROPERTIES
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
    VERSION ${PROJECT_VERSION})

# Warnings apply to the library sources only, not to the consumers.
# -Werror=return-type: a non-void function without return is undefined behavior.
target_compile_options(cpptools PRIVATE
    -Wall -Wextra -Wunused -pedantic -Werror=return-type)

target_link_libraries(cpptools PUBLIC Threads::Threads)

# plog records the source file of each message (shown by plog_easy_init's
# FileLineFormatter). PUBLIC: the file is captured where the PLOG* macro is
# expanded, i.e. in the consumers' code.
target_compile_definitions(cpptools PUBLIC PLOG_CAPTURE_FILE)

#
# Unit tests: one Unity executable per test/src/test_<Module>.cpp, run by ctest
#

if(CPPTOOLS_BUILD_TESTS)
    enable_testing()
    file(GLOB CPPTOOLS_TEST_SOURCES CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/test/src/test_*.cpp")
    foreach(test_source ${CPPTOOLS_TEST_SOURCES})
        get_filename_component(test_name "${test_source}" NAME_WE)
        add_executable(${test_name} "${test_source}")
        target_include_directories(${test_name} PRIVATE "${PROJECT_SOURCE_DIR}/test/include")
        target_compile_options(${test_name} PRIVATE
            -Wall -Wextra -Wunused -pedantic -Werror=return-type)
        target_link_libraries(${test_name} PRIVATE cpptools::cpptools)
        add_test(NAME ${test_name} COMMAND ${test_name}
            WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    endforeach()
endif()

#
# Tutorial examples: ../Docs/tutorial/examples/<module>.cpp, each built and run
# by ctest (as tutorial_<module>), so the tutorial cannot silently go stale.
#

set(CPPTOOLS_EXAMPLES_DIR "${PROJECT_SOURCE_DIR}/../Docs/tutorial/examples")
if(CPPTOOLS_BUILD_EXAMPLES AND EXISTS "${CPPTOOLS_EXAMPLES_DIR}")
    enable_testing()
    file(GLOB CPPTOOLS_EXAMPLE_SOURCES CONFIGURE_DEPENDS "${CPPTOOLS_EXAMPLES_DIR}/*.cpp")
    foreach(example_source ${CPPTOOLS_EXAMPLE_SOURCES})
        get_filename_component(example_name "${example_source}" NAME_WE)
        set(example_target "tutorial_${example_name}")
        add_executable(${example_target} "${example_source}")
        target_compile_options(${example_target} PRIVATE
            -Wall -Wextra -Wunused -pedantic -Werror=return-type)
        target_link_libraries(${example_target} PRIVATE cpptools::cpptools)
        set(example_dir "${CMAKE_CURRENT_BINARY_DIR}/tutorial")
        file(MAKE_DIRECTORY "${example_dir}")
        add_test(NAME ${example_target} COMMAND ${example_target}
            WORKING_DIRECTORY "${example_dir}")
    endforeach()
endif()
