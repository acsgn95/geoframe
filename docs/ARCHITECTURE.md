# Architecture

## The Coordinate facade

`geoframe::Coordinate` is a facade, not a god class. It stores exactly one
canonical representation and delegates all actual math to focused internal
modules under `src/transforms/`, `src/covariance/`, `src/local_frame/`,
and `src/time/`. The facade's job is to:

1. Pick the right internal transform function based on what is stored and
   what was requested.
2. Own construction, canonicalization, and frame inspection.

It does not contain trigonometry, rotation matrices, or iterative
algorithms itself.

## Value types vs. frame descriptors vs. canonical coordinates

Three distinct families of types exist, and GeoFrame is careful not to
merge them:

- **Coordinate value types** (`Geodetic`, `ECEF`, `ENU`, `NED`, `ECI`):
  plain numeric structs. They carry no frame information. An `ENU{1,2,3}`
  by itself does not tell you *which* local frame it is relative to.
- **Frame descriptors** (`ECEFFrame`, `ENUFrame`, `NEDFrame`, `TimePoint`
  for ECI): the information needed to interpret a value type. `ENUFrame`
  carries the geodetic origin and validity policy; `ECEFFrame` carries
  nothing because ECEF is a single unambiguous global frame.
- **Canonical coordinates** (`ENUCoordinate`, `NEDCoordinate`,
  `ECICoordinate`, plus bare `ECEF`): a value type paired with the frame
  descriptor needed to interpret it. This is what `Coordinate` actually
  stores, via:

  ```cpp
  using CanonicalCoordinate =
      std::variant<ECEF, ENUCoordinate, NEDCoordinate, ECICoordinate>;
  ```

## Why only one representation is stored

```cpp
class Coordinate
{
private:
    CanonicalCoordinate canonical_;
};
```

Storing every representation simultaneously (`Geodetic geodetic_; ECEF
ecef_; ENU enu_; ...`) would let them drift out of sync — e.g. if only
`ecef_` were updated by a mutating operation, `geodetic_` would silently go
stale. GeoFrame instead keeps exactly one representation authoritative and
computes every other view on demand. `Coordinate` is also immutable:
every transformation and canonicalization returns a new value.

## The ECEF transformation hub

Coordinate transformation math is expressed entirely as `X <-> ECEF`
functions:

```text
Geodetic <-> ECEF   (src/transforms/geodetic_ecef.cpp)
ENU      <-> ECEF   (src/transforms/enu_ecef.cpp)
NED      <-> ECEF   (src/transforms/ned_ecef.cpp)
ECI      <-> ECEF   (src/transforms/eci_ecef.cpp)
```

Any other pair of frames is composed through ECEF rather than getting its
own closed-form derivation:

```mermaid
flowchart LR
    Geodetic <--> ECEF
    ENU <--> ECEF
    NED <--> ECEF
    ECI <--> ECEF
    ENU -.->|"ENU -> ECEF -> ECI"| ECI
    NED -.->|"NED -> ECEF -> Geodetic"| Geodetic
```

This is a deliberate simplification: it means GeoFrame only has to get
four transformation pairs right (and test them thoroughly) instead of
`n * (n-1)` direct formulas, and it guarantees the frames agree with each
other by construction rather than by convention discipline.

One exception exists for efficiency, not for a new formula: when ENU and
NED share the same local tangent origin, their axes are a fixed
permutation of each other (`N=North, E=East, D=-Up`) — see
[COORDINATE_FRAMES.md](COORDINATE_FRAMES.md). GeoFrame still derives this
permutation from the same rotation matrices used for the ECEF hub
(`src/transforms/local_frame_rotation.cpp`); it is not an independently
maintained formula.

## Why canonical storage and the transformation hub are different ideas

`ECEFFrame` being the transformation hub does not mean `Coordinate`
prefers to store ECEF. `Coordinate::FromGeodetic(g, ENUFrame{...})`
converts through ECEF internally, but stores the result as
`ENUCoordinate` — ECEF is used and then discarded. Reading back
`toECEF()` on that instance re-derives it from the stored ENU value. This
lets callers choose the storage representation that matches their
workload (e.g. keep everything canonical in a local frame if that's what
the rest of the application consumes) without changing how the
transformation math itself works.

## Covariance architecture

Covariance transformation reuses exactly the same rotation matrices as
coordinate transformation (`src/transforms/local_frame_rotation.cpp`,
`src/transforms/eci_ecef.cpp`) rather than maintaining a parallel set of
rotation definitions. `src/covariance/covariance_transform.cpp` builds a
`Matrix3` rotation, applies `P' = R P R^T`, and converts back to
`Covariance3`. See [COVARIANCE.md](COVARIANCE.md) for the full model.

## Internal module layout

```text
include/geoframe/        Public API (facade, value types, frame types,
                          covariance, time, ellipsoid, transform results)

src/
├── coordinate.cpp        Coordinate facade implementation
├── transforms/            Geodetic/ENU/NED/ECI <-> ECEF, shared rotations
├── covariance/            Covariance3, covariance transforms
├── local_frame/           Validity classification, curvature estimate
├── time/                  Julian date, simplified Earth rotation angle
└── detail/                Matrix3 (internal, never exposed publicly)
```

Everything under `src/` is a private implementation detail: none of it is
installed or included by the umbrella header `geoframe/geoframe.hpp`.
