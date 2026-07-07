// Basic Geodetic <-> ECEF usage.
#include <iostream>

#include <geoframe/geoframe.hpp>

int main()
{
    using namespace geoframe;

    const auto point = Coordinate::FromGeodetic(
        Geodetic{
            .latitude_deg = 41.0082,
            .longitude_deg = 28.9784,
            .altitude_m = 120.0,
        },
        ECEFFrame{}
    );

    const ECEF ecef = point.toECEF();
    std::cout << "ECEF: " << ecef.x_m << ", " << ecef.y_m << ", "
              << ecef.z_m << " m\n";

    const Geodetic geodetic = point.toGeodetic();
    std::cout << "Geodetic roundtrip: " << geodetic.latitude_deg << ", "
              << geodetic.longitude_deg << ", " << geodetic.altitude_m
              << "\n";

    return 0;
}
