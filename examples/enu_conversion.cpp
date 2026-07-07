// ENU local tangent frame conversion and validity assessment.
#include <iostream>

#include <geoframe/geoframe.hpp>

int main()
{
    using namespace geoframe;

    const auto point = Coordinate::FromGeodetic(
        Geodetic{
            .latitude_deg = 41.01,
            .longitude_deg = 29.01,
            .altitude_m = 150.0,
        },
        ECEFFrame{}
    );

    const ENUFrame frame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };

    const auto result = point.toENU(frame);
    const ENU& enu = result.value;

    std::cout << "ENU: east=" << enu.east_m << " north=" << enu.north_m
              << " up=" << enu.up_m << " m\n";
    std::cout << "Horizontal distance: "
              << result.assessment.metrics.horizontal_distance_m << " m\n";

    switch (result.assessment.validity)
    {
        case LocalFrameValidity::Valid:
            std::cout << "Local frame validity: Valid\n";
            break;
        case LocalFrameValidity::Warning:
            std::cout << "Local frame validity: Warning\n";
            break;
        case LocalFrameValidity::Critical:
            std::cout << "Local frame validity: Critical\n";
            break;
    }

    return 0;
}
