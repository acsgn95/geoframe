#pragma once

#include <geoframe/ellipsoid.hpp>
#include <geoframe/frame_types.hpp>
#include <geoframe/transform_result.hpp>

namespace geoframe::detail
{

/// Computes LocalFrameMetrics/LocalFrameAssessment for a point at the
/// given local tangent-plane coordinates, relative to a local frame whose
/// origin is at `originLatitudeDeg` with the given validity policy.
///
/// Shared by both ENU and NED assessment since the metrics only depend on
/// horizontal/vertical displacement magnitudes, which are identical
/// between ENU and NED for equivalent origins (see docs/LOCAL_FRAMES.md).
[[nodiscard]] LocalFrameAssessment assessLocalFrame(
    double eastOrNorthComponent,
    double northOrEastComponent,
    double upOrDownComponent,
    double originLatitudeDeg,
    const LocalFrameValidityPolicy& policy,
    const Ellipsoid& ellipsoid = WGS84
) noexcept;

} // namespace geoframe::detail
