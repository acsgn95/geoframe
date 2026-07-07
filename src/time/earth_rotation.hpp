#pragma once

#include <geoframe/time.hpp>

namespace geoframe::detail
{

/// Simplified Greenwich Mean Sidereal Time, in radians, normalized to
/// [0, 2*pi). Used as the ECI <-> ECEF rotation angle about the Z axis.
///
/// Implements the standard IAU 1982 GMST polynomial in Julian centuries of
/// UT1 since J2000.0, but treats the input epoch as UTC directly (no
/// UT1-UTC correction, no polar motion, no precession/nutation -- see
/// docs/ECI_AND_TIME.md). Adequate for consistent, self-referential
/// roundtrip behavior; not astrometric-grade.
[[nodiscard]] double greenwichMeanSiderealTimeRad(
    const TimePoint& epoch
) noexcept;

} // namespace geoframe::detail
