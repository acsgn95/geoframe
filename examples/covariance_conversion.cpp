// Covariance propagation from ECEF into a local ENU frame.
#include <iostream>

#include <geoframe/geoframe.hpp>

int main()
{
    using namespace geoframe;

    const ECEF ecef = Coordinate::FromGeodetic(
                           Geodetic{
                               .latitude_deg = 41.0,
                               .longitude_deg = 29.0,
                               .altitude_m = 100.0,
                           },
                           ECEFFrame{}
    )
                           .toECEF();

    // Isotropic 1 m^2 positional covariance.
    const Covariance3 covariance(1.0, 0.0, 0.0, 1.0, 0.0, 1.0);

    const CoordinateWithCovariance<ECEF> ecefWithCovariance{
        .value = ecef,
        .covariance = covariance,
    };

    const ENUFrame frame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };

    const auto result = transformToENU(ecefWithCovariance, frame);

    std::cout << "ENU covariance diagonal: "
              << result.coordinate.covariance.xx() << ", "
              << result.coordinate.covariance.yy() << ", "
              << result.coordinate.covariance.zz() << "\n";
    std::cout << "Trace preserved: " << result.coordinate.covariance.trace()
              << " (source trace = " << covariance.trace() << ")\n";

    return 0;
}
