# Numerical Accuracy

GeoFrame distinguishes two different kinds of "accuracy" that are easy to
conflate:

- **Mathematical / numerical consistency**: does converting a value from
  frame A to frame B and back reproduce the original value, to within
  floating-point precision? This is testable and is what the automated
  test suite (`tests/test_roundtrip.cpp`, `tests/test_covariance_*.cpp`)
  verifies.
- **Physical reference-frame model accuracy**: does the transformation
  match reality to some absolute precision (e.g. does GeoFrame's ECI
  agree with a real satellite's true inertial position)? This depends on
  which physical effects the model accounts for (Earth orientation
  parameters, geoid vs. ellipsoid, etc.), which GeoFrame's initial scope
  deliberately does not fully model. See [ECI_AND_TIME.md](ECI_AND_TIME.md)
  and [LOCAL_FRAMES.md](LOCAL_FRAMES.md).

A transformation can be numerically excellent while its physical model is
simplified — this is expected and documented per-domain below, rather
than presented as a single "accuracy" number.

## Coordinate roundtrip tolerances

| Roundtrip | Expected agreement |
|---|---|
| Geodetic -> ECEF -> Geodetic | sub-millimeter (position), ~1e-9 deg (angle) for non-degenerate latitude/longitude |
| ECEF -> Geodetic -> ECEF | sub-millimeter |
| ENU -> ECEF -> ENU | sub-millimeter, at any distance from the origin (the rotation is exact) |
| NED -> ECEF -> NED | sub-millimeter |
| ENU -> ECEF -> NED -> ECEF -> ENU | sub-millimeter (composed rotation, not independently re-derived) |
| ECI -> ECEF -> ECI (same epoch) | near floating-point precision (pure rotation, no iteration involved) |

The Geodetic <-> ECEF conversion uses an iterative algorithm on the ECEF
-> Geodetic direction (fixed-point iteration on latitude, converging to
`1e-12` radians or 20 iterations, whichever comes first — deterministic,
not "run until it looks converged"). The polar case (`p < 1e-9 m` from
the rotation axis) is handled with a closed-form branch rather than
iterating through a near-zero division.

## Covariance roundtrip tolerances

Because every currently-supported covariance transformation is a pure
rotation (`P' = R P R^T` with orthogonal `R`), roundtrips agree near
floating-point precision:

- Trace is preserved under any pure rotation (`tr(R P R^T) = tr(P)`).
- Determinant is preserved under any pure rotation
  (`det(R P R^T) = det(P)` since `det(R) = ±1` for orthogonal `R`).
- Symmetry is preserved (`(R P R^T)^T = R P^T R^T = R P R^T` for
  symmetric `P`); `Covariance3` construction from a rotated matrix
  averages the two off-diagonal mirror entries as a defensive measure
  against floating-point asymmetry, not because the math is expected to
  be asymmetric.
- Isotropic covariance (`P = sigma^2 * I`) is invariant under any pure
  rotation, since `R (sigma^2 I) R^T = sigma^2 R R^T = sigma^2 I`.

These properties are exercised directly in
`tests/test_covariance_ecef_enu.cpp`, `tests/test_covariance_ecef_ned.cpp`,
`tests/test_covariance_enu_ned.cpp`, and `tests/test_covariance_eci.cpp`.

## Local tangent-plane interpretation limits

A local ENU/NED transformation is numerically exact relative to its own
mathematical definition (rotation + translation against the ellipsoid)
at any distance. What becomes inappropriate over large spatial extents is
the flat-tangent-plane *interpretation* of that local frame, which is a
separate, geometric concern tracked by `LocalFrameAssessment` — see
[LOCAL_FRAMES.md](LOCAL_FRAMES.md). Do not read a `Warning`/`Critical`
classification as evidence of numerical error; check
`estimated_curvature_deviation_m` for the geometric magnitude involved
instead.

## ECI model accuracy

See [ECI_AND_TIME.md](ECI_AND_TIME.md) for the full discussion. In short:
excellent self-consistency (roundtrips, covariance rotation properties),
but the simplified GMST-only Earth rotation model has bounded but
non-astrometric absolute accuracy against real-world Earth orientation.
