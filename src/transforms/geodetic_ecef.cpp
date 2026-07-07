#include "geodetic_ecef.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

#include "../detail/angles.hpp"

namespace geoframe::detail
{

namespace
{

constexpr int kMaxIterations = 20;
constexpr double kConvergenceToleranceRad = 1e-12;
constexpr double kPolarAxisEpsilonM = 1e-9;

void validateFinite(double value, const char* name)
{
    if (!std::isfinite(value))
    {
        throw std::invalid_argument(
            std::string("geoframe: non-finite value for ") + name
        );
    }
}

} // namespace

ECEF geodeticToECEF(const Geodetic& geodetic, const Ellipsoid& ellipsoid)
{
    validateFinite(geodetic.latitude_deg, "Geodetic::latitude_deg");
    validateFinite(geodetic.longitude_deg, "Geodetic::longitude_deg");
    validateFinite(geodetic.altitude_m, "Geodetic::altitude_m");

    if (geodetic.latitude_deg < -90.0 || geodetic.latitude_deg > 90.0)
    {
        throw std::invalid_argument(
            "geoframe: Geodetic::latitude_deg must be within [-90, 90]"
        );
    }

    const double lat = toRadians(geodetic.latitude_deg);
    const double lon = toRadians(geodetic.longitude_deg);
    const double h = geodetic.altitude_m;

    const double sinLat = std::sin(lat);
    const double cosLat = std::cos(lat);
    const double sinLon = std::sin(lon);
    const double cosLon = std::cos(lon);

    const double e2 = ellipsoid.firstEccentricitySquared();
    const double N =
        ellipsoid.semi_major_axis_m
        / std::sqrt(1.0 - e2 * sinLat * sinLat);

    return ECEF{
        .x_m = (N + h) * cosLat * cosLon,
        .y_m = (N + h) * cosLat * sinLon,
        .z_m = (N * (1.0 - e2) + h) * sinLat,
    };
}

Geodetic ecefToGeodetic(const ECEF& ecef, const Ellipsoid& ellipsoid)
{
    validateFinite(ecef.x_m, "ECEF::x_m");
    validateFinite(ecef.y_m, "ECEF::y_m");
    validateFinite(ecef.z_m, "ECEF::z_m");

    const double x = ecef.x_m;
    const double y = ecef.y_m;
    const double z = ecef.z_m;

    const double p = std::sqrt(x * x + y * y);
    const double lon = std::atan2(y, x);

    const double a = ellipsoid.semi_major_axis_m;
    const double b = ellipsoid.semiMinorAxis();
    const double e2 = ellipsoid.firstEccentricitySquared();

    // Polar-axis singularity: longitude is undefined at the poles, but we
    // still return atan2(y, x) (== 0 when x == y == 0) for determinism.
    if (p < kPolarAxisEpsilonM)
    {
        const double lat = z >= 0.0 ? kPi / 2.0 : -kPi / 2.0;
        const double alt = std::fabs(z) - b;
        return Geodetic{
            .latitude_deg = toDegrees(lat),
            .longitude_deg = toDegrees(lon),
            .altitude_m = alt,
        };
    }

    // Fixed-point iteration on latitude, following the standard
    // ECEF -> Geodetic algorithm (see e.g. Bowring's method family).
    double lat = std::atan2(z, p * (1.0 - e2));
    double alt = 0.0;

    for (int iteration = 0; iteration < kMaxIterations; ++iteration)
    {
        const double sinLat = std::sin(lat);
        const double N = a / std::sqrt(1.0 - e2 * sinLat * sinLat);
        alt = p / std::cos(lat) - N;

        const double newLat = std::atan2(z, p * (1.0 - e2 * N / (N + alt)));

        const double delta = std::fabs(newLat - lat);
        lat = newLat;

        if (delta < kConvergenceToleranceRad)
        {
            break;
        }
    }

    // Recompute altitude once more with the converged latitude for
    // consistency.
    const double sinLat = std::sin(lat);
    const double N = a / std::sqrt(1.0 - e2 * sinLat * sinLat);
    alt = p / std::cos(lat) - N;

    return Geodetic{
        .latitude_deg = toDegrees(lat),
        .longitude_deg = toDegrees(lon),
        .altitude_m = alt,
    };
}

} // namespace geoframe::detail
