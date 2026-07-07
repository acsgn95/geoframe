# GeoFrame

A lightweight, dependency-free C++20 library for representing a spatial
point across Earth reference frames and propagating its positional
covariance between them.

GeoFrame models **one physical spatial point** and lets you express it in
different global and local coordinate frames — Geodetic, ECEF, ECI, ENU,
NED — through a small, strongly typed public API centered on a single
`geoframe::Coordinate` class.

## Core design philosophy

> A GeoFrame `Coordinate` represents one physical spatial point. The
> coordinate has exactly one canonical internal representation, while other
> coordinate views are calculated through the ECEF transformation hub.

GeoFrame deliberately separates concepts that are easy to conflate:

- **Coordinate value** — a plain numeric struct (`Geodetic`, `ECEF`, `ENU`,
  `NED`, `ECI`) with no frame information attached.
- **Reference frame definition** — a typed descriptor (`ECEFFrame`,
  `ENUFrame`, `NEDFrame`, or an epoch `TimePoint` for ECI) that gives a
  value meaning.
- **Canonical storage frame** — the *one* representation a given
  `Coordinate` actually stores.
- **Transformation result** — what you get back from a conversion,
  sometimes bundled with a geometric suitability assessment.
- **Local frame validity assessment** — a judgement about whether treating
  a local tangent plane as flat is still reasonable, kept separate from
  transformation correctness.
- **Coordinate covariance** — an uncertainty model, always tied to the
  frame its axes are expressed in.

These stay as separate, small types instead of being folded into one large
`Coordinate` god-object.

## Supported coordinate frames

| Frame    | Kind   | Units                          |
|----------|--------|---------------------------------|
| Geodetic | Global | degrees, degrees, meters (ellipsoidal altitude) |
| ECEF     | Global | meters (Earth-fixed, rotates with Earth) |
| ECI      | Global | meters (quasi-inertial, needs an epoch) |
| ENU      | Local  | meters (East, North, Up; needs a geodetic origin) |
| NED      | Local  | meters (North, East, Down; needs a geodetic origin) |

## Canonical storage vs. the ECEF transformation hub

**Canonical storage frame != transformation hub.** These are two different
architectural ideas that are easy to conflate:

- The **transformation hub** is ECEF: all coordinate math is expressed as
  `X <-> ECEF` conversions, and cross-frame conversions (e.g. ENU -> ECI)
  are always composed through it (`ENU -> ECEF -> ECI`). GeoFrame never
  implements a direct ENU -> ECI or NED -> Geodetic formula.
- The **canonical storage frame** is whichever single representation a
  particular `Coordinate` instance actually holds
  (`std::variant<ECEF, ENUCoordinate, NEDCoordinate, ECICoordinate>`).
  Constructing a `Coordinate` with `FromGeodetic(..., ENUFrame{...})`
  stores it as `ENUCoordinate`, not as ECEF — even though ECEF was used as
  the hub to get there.

Only one representation is ever stored. Every other view (`toGeodetic()`,
`toECEF()`, `toENU()`, ...) is computed on demand, so there is never a risk
of two cached representations silently disagreeing.

## Local frames need an origin

`ENUFrame` and `NEDFrame` both carry a `Geodetic origin`. The origin's
latitude/longitude fix the local tangent-plane orientation; its altitude
places the tangent plane's anchor point in ECEF. There is no such thing as
"the" ENU frame — only "ENU relative to this origin".

## Local frame validity is not a transformation failure

ENU/NED <-> ECEF math is mathematically exact at any distance from the
origin. What changes with distance is whether *interpreting* that local
Cartesian frame as a flat tangent plane still makes physical sense — the
Earth is curved, so far enough from the origin the flat-plane picture
stops being a good approximation of the ellipsoid surface.

`toENU()` / `toNED()` return a `LocalTransformResult<T>` containing both
the transformed value and a `LocalFrameAssessment` (`Valid` / `Warning` /
`Critical`, plus horizontal/spatial distance and an estimated
ellipsoid-curvature deviation). GeoFrame never prints, logs, or throws on
this — the assessment is data, and the calling application decides what
"Warning" or "Critical" means for it. See [docs/LOCAL_FRAMES.md](docs/LOCAL_FRAMES.md).

## ECI always requires an epoch

ECI is only meaningful together with a point in time, because it is
quasi-inertial: it does not rotate with the Earth. GeoFrame has no
`toECI()` overload that omits the epoch, and `ECICoordinate` always stores
the epoch it was computed for. Converting to a *different* target epoch is
a well-defined physical operation (see [docs/ECI_AND_TIME.md](docs/ECI_AND_TIME.md)) — it is
never treated as a no-op.

## Covariance is frame-dependent

A `Covariance3` matrix is expressed in the axes of whatever coordinate
frame it currently describes. Moving a point from one frame to another
rotates its covariance the same way the point itself was rotated
(`P_target = J * P_source * J^T`), reusing the exact same rotation
matrices as the coordinate transform — coordinate and covariance code
never duplicate rotation math. See [docs/COVARIANCE.md](docs/COVARIANCE.md).

## Build instructions

Requires a C++20 compiler and CMake >= 3.20. GoogleTest is fetched
automatically via `FetchContent` only when tests are enabled.

```bash
git clone <repository-url>
cd GeoFrame

cmake -S . -B build \
    -DGEOFRAME_BUILD_TESTS=ON

cmake --build build
```

## Test instructions

```bash
ctest \
    --test-dir build \
    --output-on-failure
```

## Installation instructions

```bash
cmake --install build --prefix /path/to/install
```

Consumers then use:

```cmake
find_package(GeoFrame REQUIRED)

target_link_libraries(
    my_application
    PRIVATE
        GeoFrame::GeoFrame
)
```

## Basic Geodetic/ECEF example

```cpp
#include <geoframe/geoframe.hpp>

using namespace geoframe;

const auto point = Coordinate::FromGeodetic(
    Geodetic{
        .latitude_deg = 41.0082,
        .longitude_deg = 28.9784,
        .altitude_m = 120.0
    },
    ECEFFrame{}
);

const ECEF ecef = point.toECEF();
const Geodetic geodetic = point.toGeodetic();
```

## ENU example

```cpp
const ENUFrame frame{
    .origin = Geodetic{
        .latitude_deg = 41.0,
        .longitude_deg = 29.0,
        .altitude_m = 100.0
    }
};

const auto result = point.toENU(frame);
const ENU& enu = result.value;
```

## NED example

```cpp
const NEDFrame frame{
    .origin = Geodetic{
        .latitude_deg = 41.0,
        .longitude_deg = 29.0,
        .altitude_m = 100.0
    }
};

const auto result = point.toNED(frame);
const NED& ned = result.value;
```

## Local frame validity example

```cpp
const auto result = point.toENU(frame);

if (result.assessment.validity == LocalFrameValidity::Warning)
{
    // Application-level decision: log, warn the user, reject, etc.
    // GeoFrame itself never logs or throws for this.
}
```

## Covariance transformation example

```cpp
const CoordinateWithCovariance<ECEF> ecef{
    .value = point.toECEF(),
    .covariance = Covariance3(1.0, 0.0, 0.0, 1.0, 0.0, 1.0), // 1 m^2 isotropic
};

const auto result = transformToENU(ecef, frame);
const Covariance3& enuCovariance = result.coordinate.covariance;
```

## ECI example

```cpp
const TimePoint epoch{.value = std::chrono::system_clock::now()};

const ECI eci = point.toECI(epoch);
```

## Accuracy and limitation notes

- Geodetic <-> ECEF and ENU/NED <-> ECEF roundtrips are numerically
  accurate to sub-millimeter precision for normal terrestrial ranges.
- ECI <-> ECEF uses a simplified Earth-rotation model (GMST about a single
  Z axis); it is numerically self-consistent but is **not** an
  astrometric-grade physical model (no UT1/TAI/TT distinction, no polar
  motion, no precession/nutation). See [docs/ECI_AND_TIME.md](docs/ECI_AND_TIME.md).
- Local frame validity thresholds describe the geometric suitability of a
  flat tangent-plane interpretation, not a numerical error bound of the
  transformation itself. See [docs/NUMERICAL_ACCURACY.md](docs/NUMERICAL_ACCURACY.md).

## Documentation

- [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — facade, canonical
  storage, transformation composition.
- [docs/COORDINATE_FRAMES.md](docs/COORDINATE_FRAMES.md) — units and axis
  conventions for every frame.
- [docs/LOCAL_FRAMES.md](docs/LOCAL_FRAMES.md) — ENU/NED origins,
  curvature, validity policy.
- [docs/COVARIANCE.md](docs/COVARIANCE.md) — covariance units, rotation,
  Jacobian propagation.
- [docs/ECI_AND_TIME.md](docs/ECI_AND_TIME.md) — epoch handling, Earth
  rotation model, limitations.
- [docs/NUMERICAL_ACCURACY.md](docs/NUMERICAL_ACCURACY.md) — expected
  tolerances and the mathematical-vs-physical accuracy distinction.
