#pragma once

namespace geoframe
{

/// Geodetic coordinate on the configured reference ellipsoid.
///
/// Units:
///   latitude_deg  - degrees, valid range [-90, 90]
///   longitude_deg - degrees
///   altitude_m    - meters, ellipsoidal (height above the reference
///                   ellipsoid, NOT orthometric / mean-sea-level height)
struct Geodetic
{
    double latitude_deg;
    double longitude_deg;
    double altitude_m;
};

/// Earth-Centered, Earth-Fixed Cartesian coordinate.
///
/// Units: meters. Origin at the Earth's center of mass, X axis through the
/// prime meridian at the equator, Z axis through the north pole, Y
/// completing a right-handed frame. Rotates with the Earth.
struct ECEF
{
    double x_m;
    double y_m;
    double z_m;
};

/// East-North-Up local tangent-plane coordinate.
///
/// Units: meters, relative to an ENUFrame origin.
/// Axis convention: X = East, Y = North, Z = Up. Right-handed.
struct ENU
{
    double east_m;
    double north_m;
    double up_m;
};

/// North-East-Down local tangent-plane coordinate.
///
/// Units: meters, relative to a NEDFrame origin.
/// Axis convention: X = North, Y = East, Z = Down. Right-handed.
struct NED
{
    double north_m;
    double east_m;
    double down_m;
};

/// Earth-Centered Inertial Cartesian coordinate.
///
/// Units: meters. Quasi-inertial frame that does not rotate with the
/// Earth; only meaningful together with an associated epoch (see
/// TimePoint / ECICoordinate).
struct ECI
{
    double x_m;
    double y_m;
    double z_m;
};

} // namespace geoframe
