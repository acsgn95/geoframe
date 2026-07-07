#include "local_frame_rotation.hpp"

#include <cmath>

#include "../detail/angles.hpp"

namespace geoframe::detail
{

Matrix3 enuRotationFromECEF(
    double originLatitudeRad,
    double originLongitudeRad
) noexcept
{
    const double sinLat = std::sin(originLatitudeRad);
    const double cosLat = std::cos(originLatitudeRad);
    const double sinLon = std::sin(originLongitudeRad);
    const double cosLon = std::cos(originLongitudeRad);

    return Matrix3{
        .m = {
            // East
            {-sinLon, cosLon, 0.0},
            // North
            {-sinLat * cosLon, -sinLat * sinLon, cosLat},
            // Up
            {cosLat * cosLon, cosLat * sinLon, sinLat},
        }
    };
}

Matrix3 enuToNedPermutation() noexcept
{
    return Matrix3{
        .m = {
            {0.0, 1.0, 0.0},
            {1.0, 0.0, 0.0},
            {0.0, 0.0, -1.0},
        }
    };
}

Matrix3 nedRotationFromECEF(
    double originLatitudeRad,
    double originLongitudeRad
) noexcept
{
    return enuToNedPermutation()
        * enuRotationFromECEF(originLatitudeRad, originLongitudeRad);
}

Matrix3 enuRotationFromECEF(const ENUFrame& frame) noexcept
{
    return enuRotationFromECEF(
        toRadians(frame.origin.latitude_deg),
        toRadians(frame.origin.longitude_deg)
    );
}

Matrix3 nedRotationFromECEF(const NEDFrame& frame) noexcept
{
    return nedRotationFromECEF(
        toRadians(frame.origin.latitude_deg),
        toRadians(frame.origin.longitude_deg)
    );
}

} // namespace geoframe::detail
