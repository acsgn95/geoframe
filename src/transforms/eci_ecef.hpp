#pragma once

#include <geoframe/coordinate_types.hpp>
#include <geoframe/time.hpp>

#include "../detail/matrix3.hpp"

namespace geoframe::detail
{

/// Rotation matrix R such that `ecef = R * eci` at the given epoch:
/// rotation about the Z axis by the Greenwich Mean Sidereal Time angle.
/// Shared by coordinate and covariance transforms.
[[nodiscard]] Matrix3 eciToECEFRotation(const TimePoint& epoch) noexcept;

[[nodiscard]] ECEF eciToECEF(const ECI& eci, const TimePoint& epoch);

[[nodiscard]] ECI ecefToECI(const ECEF& ecef, const TimePoint& epoch);

} // namespace geoframe::detail
