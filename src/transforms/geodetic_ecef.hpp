#pragma once

#include <geoframe/coordinate_types.hpp>
#include <geoframe/ellipsoid.hpp>

namespace geoframe::detail
{

/// Converts Geodetic (degrees/degrees/meters, ellipsoidal altitude) to
/// ECEF (meters) using the closed-form standard formula.
///
/// Throws std::invalid_argument if any input value is non-finite or if
/// latitude_deg is outside [-90, 90]. Longitude is NOT normalized; any
/// finite value is accepted and used directly in the trigonometric
/// formulas (this is mathematically well-defined for any longitude).
[[nodiscard]] ECEF geodeticToECEF(
    const Geodetic& geodetic,
    const Ellipsoid& ellipsoid = WGS84
);

/// Converts ECEF (meters) to Geodetic (degrees/degrees/meters) using an
/// iterative algorithm (fixed-point iteration on latitude / height).
///
/// Convergence: iterates until the latitude change is below 1e-12 radians
/// or GEOFRAME_MAX_ITERATIONS (20) iterations are reached, whichever comes
/// first -- deterministic, no early "good enough" heuristics.
///
/// Handles the polar singularity (points on or near the Earth's rotation
/// axis) explicitly rather than dividing by a near-zero value.
///
/// Throws std::invalid_argument if any input value is non-finite.
[[nodiscard]] Geodetic ecefToGeodetic(
    const ECEF& ecef,
    const Ellipsoid& ellipsoid = WGS84
);

} // namespace geoframe::detail
