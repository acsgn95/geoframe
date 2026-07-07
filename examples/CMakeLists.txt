set(GEOFRAME_EXAMPLES
    basic_coordinate
    enu_conversion
    ned_conversion
    covariance_conversion
    eci_conversion
)

foreach(example_name ${GEOFRAME_EXAMPLES})
    add_executable(${example_name} ${example_name}.cpp)
    target_link_libraries(${example_name} PRIVATE GeoFrame::GeoFrame)
endforeach()
