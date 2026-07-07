// NED local tangent frame conversion.
#include <iostream>

#include <geoframe/geoframe.hpp>

int main()
{
    using namespace geoframe;

    const auto point = Coordinate::FromGeodetic(
        Geodetic{
            .latitude_deg = 40.99,
            .longitude_deg = 28.99,
            .altitude_m = 80.0,
        },
        ECEFFrame{}
    );

    const NEDFrame frame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };

    const auto result = point.toNED(frame);
    const NED& ned = result.value;

    std::cout << "NED: north=" << ned.north_m << " east=" << ned.east_m
              << " down=" << ned.down_m << " m\n";
    std::cout << "Spatial distance: "
              << result.assessment.metrics.spatial_distance_m << " m\n";

    return 0;
}
