include(FetchContent)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

set(GEOFRAME_TEST_SOURCES
    test_coordinate.cpp
    test_geodetic_ecef.cpp
    test_enu_ecef.cpp
    test_ned_ecef.cpp
    test_enu_ned.cpp
    test_eci_ecef.cpp
    test_local_frame_validity.cpp
    test_covariance.cpp
    test_covariance_ecef_enu.cpp
    test_covariance_ecef_ned.cpp
    test_covariance_enu_ned.cpp
    test_covariance_eci.cpp
    test_roundtrip.cpp
)

add_executable(geoframe_tests ${GEOFRAME_TEST_SOURCES})

target_link_libraries(geoframe_tests
    PRIVATE
        GeoFrame::GeoFrame
        GTest::gtest_main
)

target_include_directories(geoframe_tests
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

gtest_discover_tests(geoframe_tests)
