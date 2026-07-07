#pragma once

#include <geoframe/frame_types.hpp>

namespace geoframe
{

/// Geometric metrics describing a point's relationship to a local tangent
/// frame origin. These are geometric quality metrics for the flat-tangent-
/// plane interpretation; they are NOT numerical errors of the underlying
/// ENU/NED <-> ECEF transformation, which is exact.
struct LocalFrameMetrics
{
    /// Horizontal displacement from the local origin: sqrt(E^2 + N^2).
    double horizontal_distance_m;

    /// Full 3D displacement from the local origin.
    double spatial_distance_m;

    /// Estimated separation between the curved ellipsoid surface and the
    /// flat local tangent plane at this horizontal distance, derived from
    /// the ellipsoid's local radii of curvature at the frame origin.
    double estimated_curvature_deviation_m;
};

/// Combines a LocalFrameValidity classification with the metrics used to
/// derive it.
struct LocalFrameAssessment
{
    LocalFrameValidity validity;
    LocalFrameMetrics metrics;
};

/// Result of a coordinate transformation into a local tangent frame
/// (ENU/NED): the transformed value plus an assessment of how
/// geometrically appropriate the local tangent-plane interpretation is for
/// that point.
template<typename T>
struct LocalTransformResult
{
    T value;
    LocalFrameAssessment assessment;
};

} // namespace geoframe
