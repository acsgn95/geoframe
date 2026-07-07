#include <geoframe/covariance.hpp>

#include "../detail/matrix3.hpp"
#include "../local_frame/local_frame_assessment.hpp"
#include "../transforms/eci_ecef.hpp"
#include "../transforms/enu_ecef.hpp"
#include "../transforms/local_frame_rotation.hpp"
#include "../transforms/ned_ecef.hpp"

namespace geoframe
{

namespace
{

using detail::Matrix3;

Matrix3 toMatrix(const Covariance3& p) noexcept
{
    return Matrix3{
        .m = {
            {p.xx(), p.xy(), p.xz()},
            {p.xy(), p.yy(), p.yz()},
            {p.xz(), p.yz(), p.zz()},
        }
    };
}

Covariance3 toCovariance(const Matrix3& m) noexcept
{
    // R * P * R^T is symmetric for symmetric P by construction; average
    // the off-diagonal mirror entries to guard against floating-point
    // asymmetry rather than trusting either triangle blindly.
    return Covariance3(
        m.m[0][0],
        0.5 * (m.m[0][1] + m.m[1][0]),
        0.5 * (m.m[0][2] + m.m[2][0]),
        m.m[1][1],
        0.5 * (m.m[1][2] + m.m[2][1]),
        m.m[2][2]
    );
}

/// P_target = R * P_source * R^T
Covariance3 rotate(const Covariance3& covariance, const Matrix3& rotation)
{
    const Matrix3 p = toMatrix(covariance);
    return toCovariance(rotation * p * rotation.transposed());
}

} // namespace

Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame,
    const ENUFrame& target
)
{
    return rotate(covariance, detail::enuRotationFromECEF(target));
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    const ENUFrame& source,
    ECEFFrame
)
{
    return rotate(covariance, detail::enuRotationFromECEF(source).transposed());
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame,
    const NEDFrame& target
)
{
    return rotate(covariance, detail::nedRotationFromECEF(target));
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    const NEDFrame& source,
    ECEFFrame
)
{
    return rotate(covariance, detail::nedRotationFromECEF(source).transposed());
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    const ENUFrame& source,
    const NEDFrame& target
)
{
    // Compose through ECEF: rotation from ENU(source) axes to NED(target)
    // axes is R_ned(target) * R_enu(source)^T. When both frames share the
    // same origin this is exactly the ENU->NED permutation matrix; when
    // origins differ it is the general composed rotation.
    const Matrix3 rotation = detail::nedRotationFromECEF(target)
        * detail::enuRotationFromECEF(source).transposed();
    return rotate(covariance, rotation);
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    const NEDFrame& source,
    const ENUFrame& target
)
{
    const Matrix3 rotation = detail::enuRotationFromECEF(target)
        * detail::nedRotationFromECEF(source).transposed();
    return rotate(covariance, rotation);
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    ECEFFrame,
    const TimePoint& targetEpoch
)
{
    return rotate(covariance, detail::eciToECEFRotation(targetEpoch).transposed());
}

Covariance3 transformCovariance(
    const Covariance3& covariance,
    const TimePoint& sourceEpoch,
    ECEFFrame
)
{
    return rotate(covariance, detail::eciToECEFRotation(sourceEpoch));
}

// ---------------------------------------------------------------------
// Combined coordinate + covariance transformations.
// ---------------------------------------------------------------------

LocalCoordinateWithCovarianceResult<ENU> transformToENU(
    const CoordinateWithCovariance<ECEF>& ecef,
    const ENUFrame& frame
)
{
    const ENU enu = detail::ecefToENU(ecef.value, frame);
    const Covariance3 covariance =
        transformCovariance(ecef.covariance, ECEFFrame{}, frame);
    const LocalFrameAssessment assessment = detail::assessLocalFrame(
        enu.east_m,
        enu.north_m,
        enu.up_m,
        frame.origin.latitude_deg,
        frame.validity_policy
    );

    return LocalCoordinateWithCovarianceResult<ENU>{
        .coordinate = CoordinateWithCovariance<ENU>{
            .value = enu,
            .covariance = covariance,
        },
        .assessment = assessment,
    };
}

LocalCoordinateWithCovarianceResult<NED> transformToNED(
    const CoordinateWithCovariance<ECEF>& ecef,
    const NEDFrame& frame
)
{
    const NED ned = detail::ecefToNED(ecef.value, frame);
    const Covariance3 covariance =
        transformCovariance(ecef.covariance, ECEFFrame{}, frame);
    const LocalFrameAssessment assessment = detail::assessLocalFrame(
        ned.north_m,
        ned.east_m,
        ned.down_m,
        frame.origin.latitude_deg,
        frame.validity_policy
    );

    return LocalCoordinateWithCovarianceResult<NED>{
        .coordinate = CoordinateWithCovariance<NED>{
            .value = ned,
            .covariance = covariance,
        },
        .assessment = assessment,
    };
}

CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<ENU>& enu,
    const ENUFrame& frame
)
{
    return CoordinateWithCovariance<ECEF>{
        .value = detail::enuToECEF(enu.value, frame),
        .covariance = transformCovariance(enu.covariance, frame, ECEFFrame{}),
    };
}

CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<NED>& ned,
    const NEDFrame& frame
)
{
    return CoordinateWithCovariance<ECEF>{
        .value = detail::nedToECEF(ned.value, frame),
        .covariance = transformCovariance(ned.covariance, frame, ECEFFrame{}),
    };
}

CoordinateWithCovariance<ECI> transformToECI(
    const CoordinateWithCovariance<ECEF>& ecef,
    const TimePoint& epoch
)
{
    return CoordinateWithCovariance<ECI>{
        .value = detail::ecefToECI(ecef.value, epoch),
        .covariance = transformCovariance(ecef.covariance, ECEFFrame{}, epoch),
    };
}

CoordinateWithCovariance<ECEF> transformToECEF(
    const CoordinateWithCovariance<ECI>& eci,
    const TimePoint& epoch
)
{
    return CoordinateWithCovariance<ECEF>{
        .value = detail::eciToECEF(eci.value, epoch),
        .covariance = transformCovariance(eci.covariance, epoch, ECEFFrame{}),
    };
}

} // namespace geoframe
