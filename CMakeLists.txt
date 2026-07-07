cmake_minimum_required(VERSION 3.20)

project(GeoFrame
    VERSION 0.1.0
    DESCRIPTION "Lightweight C++20 coordinate and reference frame library"
    LANGUAGES CXX
)

option(GEOFRAME_BUILD_TESTS "Build GeoFrame tests" ON)
option(GEOFRAME_BUILD_EXAMPLES "Build GeoFrame examples" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type" FORCE)
endif()

add_library(GeoFrame
    src/coordinate.cpp
    src/transforms/geodetic_ecef.cpp
    src/transforms/enu_ecef.cpp
    src/transforms/ned_ecef.cpp
    src/transforms/eci_ecef.cpp
    src/transforms/local_frame_rotation.cpp
    src/covariance/covariance.cpp
    src/covariance/covariance_transform.cpp
    src/local_frame/local_frame_assessment.cpp
    src/local_frame/ellipsoid_curvature.cpp
    src/time/julian_date.cpp
    src/time/earth_rotation.cpp
)
add_library(GeoFrame::GeoFrame ALIAS GeoFrame)

target_compile_features(GeoFrame PUBLIC cxx_std_20)

target_include_directories(GeoFrame
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(GeoFrame PRIVATE /W4)
else()
    target_compile_options(GeoFrame PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GNUInstallDirs)

install(
    TARGETS GeoFrame
    EXPORT GeoFrameTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    DIRECTORY include/geoframe
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT GeoFrameTargets
    FILE GeoFrameTargets.cmake
    NAMESPACE GeoFrame::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GeoFrame
)

include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/GeoFrameConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/GeoFrameConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GeoFrame
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/GeoFrameConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/GeoFrameConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/GeoFrameConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GeoFrame
)

if(GEOFRAME_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(GEOFRAME_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
