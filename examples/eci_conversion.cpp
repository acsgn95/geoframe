// ECI conversion: ECI coordinates always require an explicit epoch.
#include <chrono>
#include <iostream>

#include <geoframe/geoframe.hpp>

int main()
{
    using namespace geoframe;

    const TimePoint epoch{.value = std::chrono::system_clock::now()};

    const auto point = Coordinate::FromGeodetic(
        Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 400000.0,
        },
        epoch
    );

    const ECI eci = point.toECI(epoch);
    std::cout << "ECI: " << eci.x_m << ", " << eci.y_m << ", " << eci.z_m
              << " m\n";

    // Same physical Earth-fixed point, evaluated at a later epoch: the ECI
    // representation changes because the Earth has rotated underneath it.
    const TimePoint later{.value = epoch.value + std::chrono::hours(1)};
    const ECI eciLater = point.toECI(later);
    std::cout << "ECI (+1h): " << eciLater.x_m << ", " << eciLater.y_m
              << ", " << eciLater.z_m << " m\n";

    return 0;
}
