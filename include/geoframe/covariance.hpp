#pragma once

#include <cstddef>

#include <geoframe/coordinate_types.hpp>
#include <geoframe/frame_types.hpp>
#include <geoframe/time.hpp>
#include <geoframe/transform_result.hpp>

namespace geoframe
{

/// Symmetric 3x3 positional covariance matrix, expressed in the axes of
/// some Cartesian coordinate frame (ECEF, ENU, NED, or ECI).
///
/// Units: m^2. A Covariance3 value on its own does not know which frame it
/// is expressed in -- pair it with that frame (see CoordinateWithCovariance)
/// or use transformCovariance() to move it between frames.
///
/// [ xx  xy  xz ]
/// [ xy  yy  yz ]
/// [ xz  yz  zz ]
///
/// Construction validates that all values are finite. It does not enforce
/// positive semi-definiteness (that is a stronger physical requirement
/// than "is representable"); use isPositiveSemiDefinite() to check it
/// explicitly. Invalid values are never silently repaired.
class Covariance3
{
public:
    Covariance3(
        double xx,
        double xy,
        double xz,
        double yy,
        double yz,
        double zz
    );

    [[nodiscard]] double xx() const noexcept
    {
        return xx_;
    }
    [[nodiscard]] double xy() const noexcept
    {
        return xy_;
    }
    [[nodiscard]] double xz() const noexcept
    {
        return xz_;
    }
    [[nodiscard]] double yy() const noexcept
    {
        return yy_;
    }
    [[nodiscard]] double yz() const noexcept
    {
        return yz_;
    }
    [[nodiscard]] double zz() const noexcept
    {
        return zz_;
    }

    /// Symmetric element access, 0-indexed rows/columns.
    [[nodiscard]] double at(std::size_t row, std::size_t column) const;

    /// xx + yy + zz.
    [[nodiscard]] double trace() const noexcept;

    /// Determinant of the 3x3 matrix.
    [[nodiscard]] double determinant() const noexcept;

    /// True if all leading principal minors are non-negative (within
    /// `tolerance`), i.e. the matrix is positive semi-definite.
    [[nodiscard]] bool isPositiveSemiDefinite(
        double tolerance = 1e-9
    ) const noexcept;

private:
    double xx_;
    double xy_;
    double xz_;
    double yy_;
    double yz_;
    double zz_;
};

/// Pairs a coordinate value with the covariance describing its uncertainty,
/// expressed in that same coordinate's axes.
template<typename CoordinateType>
struct CoordinateWithCovariance
{
    CoordinateType value;
    Covariance3 covariance;
};

/// Result of transforming a coordinate + covariance pair into a local
/// tangent frame: includes the same geometric suitability assessment as
/// LocalTransformResult.
template<typename T>
struct LocalCoordinateWithCovarianceResult
{
    CoordinateWithCovariance<T> coordinate;
    LocalFrameAssessment assessment;
};

// ---------------------------------------------------------------------
// Covariance-only transformations.
//
// All rotations reuse the exact same frame rotation definitions as the
// corresponding coordinate transformations (see src/transforms/*).
// ---------------------------------------------------------------------

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame source,
    const ENUFrame& target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    const ENUFrame& source,
    ECEFFrame target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame source,
    const NEDFrame& target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    const NEDFrame& source,
    ECEFFrame target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    const ENUFrame& source,
    const NEDFrame& target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    const NEDFrame& source,
    const ENUFrame& target
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame source,
    const TimePoint& targetEpoch
);

[[nodiscard]] Covariance3 transformCovariance(
    const Covariance3& covariance,
    const TimePoint& sourceEpoch,
    ECEFFrame target
);

// ---------------------------------------------------------------------
// Combined coordinate + covariance transformations.
// ---------------------------------------------------------------------

[[nodiscard]] LocalCoordinateWithCovarianceResult<ENU> transformToENU(
    const CoordinateWithCovariance<ECEF>& ecef,
    const ENUFrame& frame
);

[[nodiscard]] LocalCoordinateWithCovarianceResult<NED> transformToNED(
    const CoordinateWithCovariance<ECEF>& ecef,
    const NEDFrame& frame
);

[[nodiscard]] CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<ENU>& enu,
    const ENUFrame& frame
);

[[nodiscard]] CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<NED>& ned,
    const NEDFrame& frame
);

[[nodiscard]] CoordinateWithCovariance<ECI> transformToECI(
    const CoordinateWithCovariance<ECEF>& ecef,
    const TimePoint& epoch
);

[[nodiscard]] CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<ECI>& eci,
    const TimePoint& epoch
);

} // namespace geoframe
