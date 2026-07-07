# Covariance

## Positional covariance

GeoFrame's initial covariance scope is three-dimensional positional
covariance for Cartesian frames: ECEF, ENU, NED, ECI. Geodetic covariance
is intentionally not exposed, because mixing angular (`lat`/`lon`) and
linear (`altitude`) uncertainty units in one matrix is ambiguous without
additional convention that GeoFrame does not yet define.

## Units

Covariance values are in `m^2`, matching the meters used by ECEF/ENU/
NED/ECI position values.

## Representation

```cpp
struct Covariance3
{
    // symmetric, accessed via xx()/xy()/xz()/yy()/yz()/zz() or at(row, col)
};
```

```text
[ xx  xy  xz ]
[ xy  yy  yz ]
[ xz  yz  zz ]
```

Only the six independent values are stored (not all nine) since the
matrix is symmetric by construction. Construction validates that all six
values are finite and throws `std::invalid_argument` otherwise — an
invalid matrix is never silently repaired. Positive semi-definiteness is
a stronger physical requirement than "is representable", so it is exposed
as an explicit query (`isPositiveSemiDefinite()`) rather than enforced at
construction.

## Frame-dependent covariance axes

**A `Covariance3` value on its own does not know which frame it is
expressed in.** The same numeric matrix means something different
depending on whether its axes are ECEF, ENU, NED, or ECI. GeoFrame pairs
covariance with its frame either through `CoordinateWithCovariance<T>`
(value + covariance, frame implied by `T` plus a separately-tracked frame
descriptor) or by immediately transforming it with a function that names
both the source and target frame:

```cpp
Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame source,
    const ENUFrame& target
);
```

Moving a point between frames without also transforming its covariance is
a bug: the covariance describes uncertainty *in the axes of a specific
frame*, and those axes rotate when the frame changes.

## Jacobian propagation

The general propagation rule is:

```text
P_target = J * P_source * J^T
```

For every transformation GeoFrame currently supports, the relevant
Jacobian is a pure rotation matrix `R` (no scaling, no shear), so this
specializes to:

```text
P_target = R * P_source * R^T
```

`src/covariance/covariance_transform.cpp` implements exactly this: build
`R` using the **same** rotation-matrix functions used by the coordinate
transform code (`src/transforms/local_frame_rotation.cpp`,
`src/transforms/eci_ecef.cpp`), then apply `R P R^T`. Coordinate rotation
and covariance rotation are never independently derived — they are
guaranteed to agree because they are the same function.

## ECEF <-> ENU / ECEF <-> NED

`R` is the local tangent-frame rotation matrix built from the frame's
geodetic origin (see [COORDINATE_FRAMES.md](COORDINATE_FRAMES.md)).
`P_local = R * P_ecef * R^T`; the inverse uses `R^T`.

## ENU <-> NED

Composed as `R = R_ned(target) * R_enu(source)^T`. When both frames share
the same origin, this reduces exactly to the ENU->NED permutation/sign
matrix (`N=North, E=East, D=-Up`); when origins differ, it is the general
composed rotation — there is no separate origin-equality special case in
the covariance code, because the composed-rotation formula already
produces the correct result either way.

### Vertical-axis sign changes

Because `Down = -Up`, cross-covariance terms that involve the vertical
axis flip sign when converting between ENU and NED (with equivalent
origins):

```text
NED.xy (North-East)  =  ENU.xy (East-North)        [unchanged]
NED.xz (North-Down)  = -ENU.yz (North-Up)           [sign flips]
NED.yz (East-Down)   = -ENU.xz (East-Up)            [sign flips]
```

The diagonal terms simply permute (`NN = ENU.yy`, `EE = ENU.xx`,
`DD = ENU.zz`) without a sign change, since variance is never negative.

## ECEF <-> ECI

`R` is the same Z-axis rotation-by-GMST matrix used for coordinate
conversion (see [ECI_AND_TIME.md](ECI_AND_TIME.md)).

## Combined coordinate + covariance transforms

For convenience, `transformToENU`, `transformToNED`, `transformToECEF`,
and `transformToECI` transform a `CoordinateWithCovariance<T>` in one
call, internally calling the same coordinate-transform and
`transformCovariance` functions described above — no duplicated logic.
`transformToENU` / `transformToNED` additionally return the
`LocalFrameAssessment` for the transformed point, exactly like the plain
coordinate-only `toENU()` / `toNED()`.
