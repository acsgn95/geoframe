#include "local_frame_assessment.hpp"

#include <cmath>

#include "../detail/angles.hpp"
#include "ellipsoid_curvature.hpp"

namespace geoframe::detail
{

LocalFrameAssessment assessLocalFrame(
    double eastOrNorthComponent,
    double northOrEastComponent,
    double upOrDownComponent,
    double originLatitudeDeg,
    const LocalFrameValidityPolicy& policy,
    const Ellipsoid& ellipsoid
) noexcept
{
    const double horizontal = std::sqrt(
        eastOrNorthComponent * eastOrNorthComponent
        + northOrEastComponent * northOrEastComponent
    );
    const double spatial = std::sqrt(
        eastOrNorthComponent * eastOrNorthComponent
        + northOrEastComponent * northOrEastComponent
        + upOrDownComponent * upOrDownComponent
    );

    const double curvatureDeviation = estimatedCurvatureDeviation(
        horizontal,
        toRadians(originLatitudeDeg),
        ellipsoid
    );

    // A small absolute tolerance absorbs floating-point roundoff from the
    // ENU/NED <-> ECEF roundtrip (sub-micrometer scale) so that a point
    // placed exactly at a threshold classifies consistently regardless of
    // which coordinate path produced it. Policy thresholds are meant to be
    // meaningful at meter-to-kilometer scale, so this has no effect on real
    // classification decisions.
    constexpr double kBoundaryToleranceM = 1e-6;

    LocalFrameValidity validity = LocalFrameValidity::Valid;
    if (horizontal >= policy.critical_radius_m - kBoundaryToleranceM)
    {
        validity = LocalFrameValidity::Critical;
    }
    else if (horizontal >= policy.warning_radius_m - kBoundaryToleranceM)
    {
        validity = LocalFrameValidity::Warning;
    }

    return LocalFrameAssessment{
        .validity = validity,
        .metrics = LocalFrameMetrics{
            .horizontal_distance_m = horizontal,
            .spatial_distance_m = spatial,
            .estimated_curvature_deviation_m = curvatureDeviation,
        },
    };
}

} // namespace geoframe::detail
