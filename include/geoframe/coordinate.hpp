#pragma once

#include <variant>

#include <geoframe/coordinate_types.hpp>
#include <geoframe/frame_types.hpp>
#include <geoframe/time.hpp>
#include <geoframe/transform_result.hpp>

namespace geoframe
{

/// ENU value paired with the frame it was expressed in. Used as one of the
/// possible canonical storage representations of a Coordinate.
struct ENUCoordinate
{
    ENU value;
    ENUFrame frame;
};

/// NED value paired with the frame it was expressed in. Used as one of the
/// possible canonical storage representations of a Coordinate.
struct NEDCoordinate
{
    NED value;
    NEDFrame frame;
};

/// ECI value paired with its epoch. Used as one of the possible canonical
/// storage representations of a Coordinate.
struct ECICoordinate
{
    ECI value;
    TimePoint epoch;
};

/// The single authoritative representation stored inside a Coordinate.
/// Exactly one alternative is active at a time; all other representations
/// are computed on demand through the ECEF transformation hub.
using CanonicalCoordinate =
    std::variant<ECEF, ENUCoordinate, NEDCoordinate, ECICoordinate>;

/// Represents one physical spatial point.
///
/// A Coordinate stores exactly one canonical representation
/// (CanonicalCoordinate) and computes every other view -- Geodetic, ECEF,
/// ENU, NED, ECI -- through the ECEF transformation hub on demand. See
/// docs/ARCHITECTURE.md for the full rationale.
///
/// Coordinate is an immutable value type: every transformation returns a
/// new value rather than mutating `this`.
class Coordinate
{
public:
    // -- Construction ----------------------------------------------------

    [[nodiscard]] static Coordinate FromGeodetic(
        const Geodetic& coordinate,
        ECEFFrame frame
    );

    [[nodiscard]] static Coordinate FromGeodetic(
        const Geodetic& coordinate,
        const ENUFrame& frame
    );

    [[nodiscard]] static Coordinate FromGeodetic(
        const Geodetic& coordinate,
        const NEDFrame& frame
    );

    [[nodiscard]] static Coordinate FromGeodetic(
        const Geodetic& coordinate,
        const TimePoint& epoch
    );

    [[nodiscard]] static Coordinate FromECEF(
        const ECEF& coordinate,
        ECEFFrame frame
    );

    [[nodiscard]] static Coordinate FromECEF(
        const ECEF& coordinate,
        const ENUFrame& frame
    );

    [[nodiscard]] static Coordinate FromECEF(
        const ECEF& coordinate,
        const NEDFrame& frame
    );

    [[nodiscard]] static Coordinate FromENU(
        const ENU& coordinate,
        const ENUFrame& frame
    );

    [[nodiscard]] static Coordinate FromNED(
        const NED& coordinate,
        const NEDFrame& frame
    );

    [[nodiscard]] static Coordinate FromECI(
        const ECI& coordinate,
        const TimePoint& epoch
    );

    // -- Conversion --------------------------------------------------------

    [[nodiscard]] Geodetic toGeodetic() const;

    [[nodiscard]] ECEF toECEF() const;

    [[nodiscard]] LocalTransformResult<ENU> toENU(const ENUFrame& frame) const;

    [[nodiscard]] LocalTransformResult<NED> toNED(const NEDFrame& frame) const;

    /// Converts to ECI at `epoch`. If the canonical storage is already
    /// ECICoordinate, `epoch` is still used as the *target* epoch: the
    /// point's ECEF position is recomputed then rotated to `epoch`
    /// (physically: "where is this Earth-fixed point at this new time"),
    /// it is never treated as identical to the stored-epoch ECI value.
    [[nodiscard]] ECI toECI(const TimePoint& epoch) const;

    // -- Canonical frame inspection -----------------------------------

    [[nodiscard]] FrameType canonicalFrame() const noexcept;

    [[nodiscard]] bool isECEFCanonical() const noexcept;
    [[nodiscard]] bool isENUCanonical() const noexcept;
    [[nodiscard]] bool isNEDCanonical() const noexcept;
    [[nodiscard]] bool isECICanonical() const noexcept;

    [[nodiscard]] const ENUFrame* tryGetENUFrame() const noexcept;
    [[nodiscard]] const NEDFrame* tryGetNEDFrame() const noexcept;
    [[nodiscard]] const TimePoint* tryGetECIEpoch() const noexcept;

    // -- Canonicalization --------------------------------------------------

    [[nodiscard]] Coordinate canonicalized(ECEFFrame frame) const;
    [[nodiscard]] Coordinate canonicalized(const ENUFrame& frame) const;
    [[nodiscard]] Coordinate canonicalized(const NEDFrame& frame) const;
    [[nodiscard]] Coordinate canonicalizedECI(const TimePoint& epoch) const;

private:
    explicit Coordinate(CanonicalCoordinate canonical);

    CanonicalCoordinate canonical_;
};

} // namespace geoframe
