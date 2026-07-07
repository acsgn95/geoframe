#pragma once

#include <geoframe/coordinate_types.hpp>

namespace geoframe
{

/// Identifies which canonical storage representation a Coordinate currently
/// holds. See docs/ARCHITECTURE.md for the distinction between canonical
/// storage and the ECEF transformation hub.
enum class FrameType
{
    ECEF,
    ENU,
    NED,
    ECI
};

/// Classification of how appropriate a local tangent-plane (ENU/NED)
/// interpretation is for a given point, based on its distance from the
/// local frame origin.
///
/// This is NOT a statement about transformation correctness: the
/// ENU/NED <-> ECEF math is exact regardless of distance. It describes
/// whether treating the local frame as a flat tangent plane remains a
/// geometrically reasonable approximation. See docs/LOCAL_FRAMES.md.
enum class LocalFrameValidity
{
    Valid,
    Warning,
    Critical
};

/// Distance thresholds (meters) used to classify LocalFrameValidity for a
/// local tangent frame. Belongs to the frame definition (ENUFrame /
/// NEDFrame), not to the coordinate value itself, because it is a property
/// of how the frame is being used, not of a single point.
struct LocalFrameValidityPolicy
{
    double warning_radius_m = 50'000.0;
    double critical_radius_m = 150'000.0;
};

/// Reference frame descriptor for ECEF. Carries no data: ECEF is a single,
/// unambiguous global frame.
struct ECEFFrame
{
};

/// Reference frame descriptor for a local East-North-Up tangent frame.
///
/// The origin's latitude/longitude define the local tangent-plane
/// orientation; origin.altitude_m places the tangent plane's ECEF anchor
/// point (ellipsoidal height).
struct ENUFrame
{
    Geodetic origin;
    LocalFrameValidityPolicy validity_policy{};
};

/// Reference frame descriptor for a local North-East-Down tangent frame.
///
/// The origin's latitude/longitude define the local tangent-plane
/// orientation; origin.altitude_m places the tangent plane's ECEF anchor
/// point (ellipsoidal height).
struct NEDFrame
{
    Geodetic origin;
    LocalFrameValidityPolicy validity_policy{};
};

} // namespace geoframe
