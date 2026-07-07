#include "ellipsoid_curvature.hpp"

#include <cmath>

namespace geoframe::detail
{

double meridionalRadiusOfCurvature(
    double latitudeRad,
    const Ellipsoid& ellipsoid
) noexcept
{
    const double e2 = ellipsoid.firstEccentricitySquared();
    const double sinLat = std::sin(latitudeRad);
    const double denom = 1.0 - e2 * sinLat * sinLat;
    return ellipsoid.semi_major_axis_m * (1.0 - e2)
        / std::pow(denom, 1.5);
}

double primeVerticalRadiusOfCurvature(
    double latitudeRad,
    const Ellipsoid& ellipsoid
) noexcept
{
    const double e2 = ellipsoid.firstEccentricitySquared();
    const double sinLat = std::sin(latitudeRad);
    return ellipsoid.semi_major_axis_m
        / std::sqrt(1.0 - e2 * sinLat * sinLat);
}

double estimatedCurvatureDeviation(
    double horizontalDistanceM,
    double originLatitudeRad,
    const Ellipsoid& ellipsoid
) noexcept
{
    const double M = meridionalRadiusOfCurvature(originLatitudeRad, ellipsoid);
    const double N =
        primeVerticalRadiusOfCurvature(originLatitudeRad, ellipsoid);
    const double gaussianRadius = std::sqrt(M * N);

    return (horizontalDistanceM * horizontalDistanceM)
        / (2.0 * gaussianRadius);
}

} // namespace geoframe::detail
