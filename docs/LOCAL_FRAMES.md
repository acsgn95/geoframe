# Local Tangent Frames

ENU and NED are local tangent-plane frames: Cartesian coordinate systems
anchored at a geodetic origin and oriented to that origin's local
horizontal/vertical directions.

## Origin

```cpp
struct ENUFrame
{
    Geodetic origin;
    LocalFrameValidityPolicy validity_policy{};
};
```

`origin.latitude_deg` / `origin.longitude_deg` fix the local tangent-plane
orientation (the East/North/Up or North/East/Down unit vectors, expressed
in ECEF axes). `origin.altitude_m` is ellipsoidal height and places the
tangent plane's ECEF anchor point — it does not affect orientation.

There is no default or implicit origin. Every `ENUFrame` / `NEDFrame`
value must specify one explicitly; GeoFrame never guesses.

## Local tangent-plane geometry

Converting into a local frame is not a flat-Earth approximation — it is an
exact rotation-and-translation of the ellipsoid-based ECEF coordinate:

```text
ECEF point
    -> subtract ECEF origin
    -> rotate into local tangent-frame axes
    -> ENU or NED
```

The reverse is the inverse rotation followed by adding the origin back.
This means the ENU/NED <-> ECEF transformation is mathematically exact at
any distance from the origin — a point 500 km away converts back and
forth with the same numerical precision as a point 5 m away.

## Why validity assessment exists

What *does* change with distance is whether it is physically sensible to
treat that local Cartesian frame as a flat plane tangent to a curved,
ellipsoidal Earth. Far enough from the origin, "flat" stops being a
reasonable simplification of the ellipsoid surface, even though the
underlying rotation math used to get there remains exact.

**A `Warning` or `Critical` classification is not a statement about
transformation correctness.** It describes the geometric suitability of a
flat-tangent-plane *interpretation*, which is a modeling decision the
calling application makes — GeoFrame does not decide it, log it, or throw
because of it. See `toENU()` / `toNED()`'s `LocalTransformResult`.

## Validity policy

```cpp
struct LocalFrameValidityPolicy
{
    double warning_radius_m = 50'000.0;
    double critical_radius_m = 150'000.0;
};
```

Thresholds are horizontal-distance-from-origin radii, in meters, and
belong to the frame definition (`ENUFrame` / `NEDFrame`), not to the
coordinate value — validity is a property of how a frame is being used
across possibly many points, not a property of one point in isolation.
There is no hardcoded universal "ENU stops working here" constant; every
frame can configure its own thresholds, with the documented defaults
above as a starting point for terrestrial-scale usage.

## Local frame metrics

```cpp
struct LocalFrameMetrics
{
    double horizontal_distance_m;
    double spatial_distance_m;
    double estimated_curvature_deviation_m;
};
```

- `horizontal_distance_m`: `sqrt(E^2 + N^2)` (ENU) or `sqrt(N^2 + E^2)`
  (NED) — displacement in the local horizontal plane from the origin.
- `spatial_distance_m`: full 3D displacement from the origin.
- `estimated_curvature_deviation_m`: an estimate of how far the ellipsoid
  surface has diverged from the flat tangent plane at that horizontal
  distance. Computed from the ellipsoid's local radii of curvature at the
  origin latitude — the meridional radius `M` and prime vertical radius
  `N`, combined into a Gaussian mean radius `R = sqrt(M * N)`, with the
  standard second-order sagitta approximation
  `deviation ~= horizontal_distance^2 / (2R)`.

  **This is a geometric local-frame quality metric, not a numerical error
  estimate of the ECEF <-> ENU/NED transformation**, which is exact
  regardless of this value.

## ENU and NED assessed independently, but consistently

Calling `toENU()` and `toNED()` for equivalent origins and equivalent
physical points produces the same `horizontal_distance_m`,
`spatial_distance_m`, `estimated_curvature_deviation_m`, and `validity`
classification — the metrics only depend on displacement magnitudes,
which do not change between the two axis conventions.
