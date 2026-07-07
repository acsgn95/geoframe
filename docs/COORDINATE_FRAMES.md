# Coordinate Frames

## Geodetic

```cpp
struct Geodetic
{
    double latitude_deg;
    double longitude_deg;
    double altitude_m;
};
```

- `latitude_deg`: degrees, valid range `[-90, 90]`. Values outside this
  range are rejected (`std::invalid_argument`), never silently clamped or
  wrapped.
- `longitude_deg`: degrees. GeoFrame does not require normalization to
  `[-180, 180]`; any finite value is accepted and used directly in the
  trigonometric formulas, which are well-defined for any longitude.
- `altitude_m`: meters, **ellipsoidal** height above the configured
  ellipsoid (WGS84 by default) — not orthometric / mean-sea-level height.
  GeoFrame does not implement a geoid model.

## ECEF (Earth-Centered, Earth-Fixed)

```cpp
struct ECEF
{
    double x_m;
    double y_m;
    double z_m;
};
```

- Units: meters.
- Origin: Earth's center of mass.
- X axis: through the intersection of the equator and the prime meridian.
- Z axis: through the north pole.
- Y axis: completes a right-handed frame.
- Rotates rigidly with the Earth.

## ENU (East-North-Up)

```cpp
struct ENU
{
    double east_m;
    double north_m;
    double up_m;
};
```

- Units: meters, relative to an `ENUFrame` origin.
- Axis convention: `X = East, Y = North, Z = Up`. Right-handed.
- Orientation is derived from the origin's geodetic latitude/longitude
  (see `ENUFrame` in [LOCAL_FRAMES.md](LOCAL_FRAMES.md)).

## NED (North-East-Down)

```cpp
struct NED
{
    double north_m;
    double east_m;
    double down_m;
};
```

- Units: meters, relative to a `NEDFrame` origin.
- Axis convention: `X = North, Y = East, Z = Down`. Right-handed (unlike
  ENU, "right-handed" here means Up is replaced by Down, which flips the
  handedness role of the vertical axis relative to ENU's Z=Up — this is
  the standard aerospace/robotics convention).

### ENU/NED axis relationship (same origin only)

When an ENU frame and a NED frame share the exact same tangent-plane
origin (same latitude/longitude — altitude does not affect the rotation),
their axes are a fixed permutation of one another:

```text
N = North (enu)
E = East  (enu)
D = -Up   (enu)
```

If the two frames' origins differ, this shortcut does not apply; GeoFrame
composes the conversion through ECEF instead (see
[ARCHITECTURE.md](ARCHITECTURE.md)).

## ECI (Earth-Centered Inertial)

```cpp
struct ECI
{
    double x_m;
    double y_m;
    double z_m;
};
```

- Units: meters.
- Quasi-inertial: does not rotate with the Earth. Only meaningful together
  with an epoch (`TimePoint`) — see [ECI_AND_TIME.md](ECI_AND_TIME.md).
- GeoFrame's ECI <-> ECEF rotation is a single rotation about the Z axis
  by the (simplified) Greenwich Mean Sidereal Time angle; the Z axis is
  shared between ECI and ECEF.
