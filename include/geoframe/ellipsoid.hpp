#pragma once

namespace geoframe
{

/// Reference ellipsoid model.
///
/// GeoFrame currently ships the WGS84 ellipsoid (see geoframe::WGS84), but
/// transformation internals accept any Ellipsoid so other models could be
/// supported in the future without touching the transformation math.
struct Ellipsoid
{
    double semi_major_axis_m;
    double flattening;

    /// Semi-minor axis, b = a * (1 - f).
    [[nodiscard]] constexpr double semiMinorAxis() const noexcept
    {
        return semi_major_axis_m * (1.0 - flattening);
    }

    /// First eccentricity squared, e^2 = f * (2 - f).
    [[nodiscard]] constexpr double firstEccentricitySquared() const noexcept
    {
        return flattening * (2.0 - flattening);
    }

    /// Second eccentricity squared, e'^2 = e^2 / (1 - e^2).
    [[nodiscard]] constexpr double secondEccentricitySquared() const noexcept
    {
        const double e2 = firstEccentricitySquared();
        return e2 / (1.0 - e2);
    }
};

/// WGS84 reference ellipsoid.
inline constexpr Ellipsoid WGS84{
    .semi_major_axis_m = 6378137.0,
    .flattening = 1.0 / 298.257223563,
};

} // namespace geoframe
