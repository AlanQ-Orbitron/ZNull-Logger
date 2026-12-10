cmake_minimum_required(VERSION 3.23)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

project(
    ZNull
    VERSION 1.0.0
    DESCRIPTION "A collection of lightweight C++ utilities"
    LANGUAGES CXX
)

# --------------------------------------------------
# Configuration
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_TESTS "Enable tests" ON)
option(BUILD_EXAMPLES "Build examples" ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(FetchContent)

# --------------------------------------------------
# Dependencies
# --------------------------------------------------

find_package(spdlog CONFIG REQUIRED)
find_package(CLI11 CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS process)

# --------------------------------------------------
# Tablet
# --------------------------------------------------

add_library(ZNull-Tablet STATIC src/Tablet/Tablet.cpp)

set_target_properties(ZNull-Tablet PROPERTIES EXPORT_NAME Tablet)

target_include_directories(
    ZNull-Tablet
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# target_link_libraries(ZNull-Tablet PRIVATE <NONE>)

# --------------------------------------------------
# Arc
# --------------------------------------------------

add_library(ZNull-Arc STATIC src/Arc/Arc.cpp)

set_target_properties(ZNull-Arc PROPERTIES EXPORT_NAME Arc)

target_include_directories(
    ZNull-Arc
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(
    ZNull-Arc
    PRIVATE Boost::process
    PUBLIC CLI11::CLI11 ZNull-Tablet
)

add_executable(ArcExecutable src/Arc/main.cpp)

target_link_libraries(ArcExecutable PRIVATE ZNull-Arc)

# --------------------------------------------------
# Logger
# --------------------------------------------------

add_library(ZNull-Logger STATIC src/Logger/Logger.cpp)

set_target_properties(ZNull-Logger PROPERTIES EXPORT_NAME Logger)

target_include_directories(
    ZNull-Logger
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(ZNull-Logger PRIVATE spdlog::spdlog)

# --------------------------------------------------
# Combined Library
# --------------------------------------------------

add_library(ZNull INTERFACE)

set_target_properties(ZNull PROPERTIES EXPORT_NAME ZNull)

target_link_libraries(ZNull INTERFACE ZNull-Tablet ZNull-Arc ZNull-Logger)

# --------------------------------------------------
# Installation
# --------------------------------------------------

install(
    TARGETS ZNull ZNull-Tablet ZNull-Arc ZNull-Logger
    EXPORT ZNullTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING
    PATTERN "*.hpp"
    PATTERN "*.h"
)

# --------------------------------------------------
# CMake Package Export
# --------------------------------------------------

install(
    EXPORT ZNullTargets
    FILE ZNullTargets.cmake
    NAMESPACE ZNull::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZNull
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZNullConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/ZNullConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/ZNull"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/ZNullConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/ZNullConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/ZNullConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZNull
)

# --------------------------------------------------
# Testing
# --------------------------------------------------

if(ENABLE_TESTS)
    include(CTest)

    if(BUILD_TESTING)
        # add_subdirectory(tests)
    endif()
endif()

# --------------------------------------------------
# Examples
# --------------------------------------------------

if(BUILD_EXAMPLES)
    add_executable(ZNullExample examples/main.cpp)

    target_link_libraries(ZNullExample PRIVATE ZNull)
endif()

# --------------------------------------------------
# Packaging
# --------------------------------------------------

set(CPACK_PACKAGE_NAME "ZNull")
set(CPACK_PACKAGE_VENDOR "Zatter")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})

set(CPACK_PACKAGE_DESCRIPTION_SUMMARY
    "A collection of lightweight C++ utilities"
)

set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/AlanQ-Orbitron/ZNull")

set(CPACK_GENERATOR "TGZ;ZIP")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)

include(CPack)
