#pragma once

#include <geoframe/frame_types.hpp>

#include "../detail/matrix3.hpp"

namespace geoframe::detail
{

/// Rotation matrix R such that, for a delta vector expressed in ECEF axes
/// (target ECEF minus origin ECEF), `enu = R * delta_ecef`.
///
/// Rows are the East, North, Up unit vectors expressed in the ECEF basis,
/// derived from the local origin's geodetic latitude/longitude (radians).
/// This is the single shared trigonometric definition of local tangent
/// frame orientation: both coordinate transforms and covariance
/// transforms call this function so the two never drift apart.
[[nodiscard]] Matrix3 enuRotationFromECEF(
    double originLatitudeRad,
    double originLongitudeRad
) noexcept;

/// Rotation matrix R such that `ned = R * delta_ecef`, derived from the
/// ENU rotation by row permutation and sign flip (North, East, -Up) --
/// never independently re-derived from trigonometry, per the
/// "compose through ECEF, do not duplicate rotation math" design rule.
[[nodiscard]] Matrix3 nedRotationFromECEF(
    double originLatitudeRad,
    double originLongitudeRad
) noexcept;

/// The permutation/sign matrix P such that `nedRotation = P * enuRotation`
/// and, equivalently, `ned = P * enu` when ENU and NED share the same
/// local tangent origin: N = North(enu), E = East(enu), D = -Up(enu).
[[nodiscard]] Matrix3 enuToNedPermutation() noexcept;

/// Convenience overloads taking a frame descriptor directly (converts the
/// origin's degrees to radians internally).
[[nodiscard]] Matrix3 enuRotationFromECEF(const ENUFrame& frame) noexcept;
[[nodiscard]] Matrix3 nedRotationFromECEF(const NEDFrame& frame) noexcept;

} // namespace geoframe::detail
