#pragma once

#include <geoframe/ellipsoid.hpp>

namespace geoframe::detail
{

/// Meridional radius of curvature M at the given geodetic latitude
/// (radians): the ellipsoid's radius of curvature in the north-south
/// direction.
[[nodiscard]] double meridionalRadiusOfCurvature(
    double latitudeRad,
    const Ellipsoid& ellipsoid
) noexcept;

/// Prime vertical radius of curvature N at the given geodetic latitude
/// (radians): the ellipsoid's radius of curvature in the east-west
/// direction.
[[nodiscard]] double primeVerticalRadiusOfCurvature(
    double latitudeRad,
    const Ellipsoid& ellipsoid
) noexcept;

/// Estimates the separation (meters) between the ellipsoid surface and the
/// flat tangent plane anchored at `originLatitudeRad`, for a point
/// `horizontalDistanceM` away from the tangent point.
///
/// Approximation: uses the Gaussian mean radius of curvature
/// R = sqrt(M * N) at the origin latitude and the standard second-order
/// sagitta estimate deviation ~= d^2 / (2R). This is a geometric
/// local-frame quality metric, not a transformation error estimate.
[[nodiscard]] double estimatedCurvatureDeviation(
    double horizontalDistanceM,
    double originLatitudeRad,
    const Ellipsoid& ellipsoid
) noexcept;

} // namespace geoframe::detail
