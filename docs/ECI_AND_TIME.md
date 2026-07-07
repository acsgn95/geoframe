# ECI and Time

## Why ECI always requires an epoch

ECI is quasi-inertial: unlike ECEF, it does not rotate with the Earth.
"Where is this ECI point in ECEF" (or vice versa) is meaningless without
knowing *when* — the rotation angle between the two frames is a function
of time. GeoFrame enforces this in the type system: there is no
`toECI()` overload without a `TimePoint`, and `ECICoordinate` always
stores the epoch it was computed for.

```cpp
struct ECICoordinate
{
    ECI value;
    TimePoint epoch;
};
```

## Converting to a different epoch

`Coordinate::toECI(epoch)` and `canonicalizedECI(epoch)` always treat
`epoch` as the *target* time: they recompute the point's ECEF position
(which is well-defined and epoch-independent, since ECEF is Earth-fixed)
and then rotate that ECEF position into ECI at `epoch`. This is the
physically meaningful operation for "where is this Earth-fixed point,
expressed in inertial coordinates, at this point in time" — it is **not**
the same as reusing a previously stored ECI value at a different epoch,
and GeoFrame never treats an ECI value from one epoch as valid at another
without this recomputation.

If a `Coordinate`'s canonical storage is already `ECICoordinate` at some
epoch `t0` and you call `toECI(t1)` with `t1 != t0`, the result reflects
the same physical Earth-fixed point observed at `t1`, not the stored `t0`
value reinterpreted.

## Time abstraction

```cpp
struct TimePoint
{
    std::chrono::system_clock::time_point value;
};
```

GeoFrame treats the stored `time_point` as UTC directly. This is a
deliberate simplification (see Limitations below).

## Conceptual flow

```text
UTC
 -> Julian Date                    (src/time/julian_date.cpp)
 -> Earth Rotation Angle (GMST)    (src/time/earth_rotation.cpp)
 -> ECEF <-> ECI rotation          (src/transforms/eci_ecef.cpp)
```

These three concerns are separate modules: time conversion, Earth
rotation angle calculation, and the coordinate rotation itself are not
mixed into one function.

## Implemented model

- **Julian Date**: computed directly from the `system_clock::time_point`'s
  duration since the Unix epoch (`1970-01-01T00:00:00`), using the
  well-known Julian Date of the Unix epoch (`2440587.5`) as the anchor.
  No leap-second table is consulted beyond whatever `std::chrono` itself
  provides.
- **Earth rotation angle**: the standard IAU 1982 Greenwich Mean Sidereal
  Time polynomial in Julian centuries since J2000.0, evaluated directly
  from the (UTC-treated-as-UT1) Julian Date.
- **ECEF <-> ECI rotation**: a single rotation about the shared Z axis by
  the GMST angle: `ecef = R_z(GMST) * eci`.

## Limitations

This is a **simplified** model, not an astrometric-grade one:

- No distinction between UTC, UT1, TAI, and TT — all are treated as the
  same input time.
- No Earth Orientation Parameters (polar motion, precession, nutation).
- No leap-second correction beyond what the underlying `std::chrono`
  clock provides.

The model is internally self-consistent (ECI <-> ECEF roundtrips agree to
near floating-point precision at a fixed epoch, and covariance
transformed through it preserves trace/symmetry — see
[NUMERICAL_ACCURACY.md](NUMERICAL_ACCURACY.md)), but its absolute rotation
angle at a given real-world instant will differ from a full IERS-based
model by an amount that grows with how much polar motion/nutation
correction is being ignored. Do not use GeoFrame's ECI support where
astrometric-grade accuracy against real-world Earth orientation is
required.

## Future extensions (not implemented)

The architecture separates time conversion, rotation-angle calculation,
and coordinate rotation specifically so that a future version could
extend the middle step (Earth Orientation Parameters, UT1/TAI/TT
distinction, precession/nutation) without touching the ECEF <-> ECI
rotation call sites or the public API.
