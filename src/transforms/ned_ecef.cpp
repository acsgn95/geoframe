#include "ned_ecef.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

#include "../detail/matrix3.hpp"
#include "geodetic_ecef.hpp"
#include "local_frame_rotation.hpp"

namespace geoframe::detail
{

namespace
{

void validateFinite(double value, const char* name)
{
    if (!std::isfinite(value))
    {
        throw std::invalid_argument(
            std::string("geoframe: non-finite value for ") + name
        );
    }
}

} // namespace

ECEF nedToECEF(const NED& ned, const NEDFrame& frame)
{
    validateFinite(ned.north_m, "NED::north_m");
    validateFinite(ned.east_m, "NED::east_m");
    validateFinite(ned.down_m, "NED::down_m");

    const ECEF origin = geodeticToECEF(frame.origin);
    const Matrix3 rotation = nedRotationFromECEF(frame);

    const Vector3 deltaECEF =
        rotation.transposed()
        * Vector3{ned.north_m, ned.east_m, ned.down_m};

    return ECEF{
        .x_m = origin.x_m + deltaECEF.x,
        .y_m = origin.y_m + deltaECEF.y,
        .z_m = origin.z_m + deltaECEF.z,
    };
}

NED ecefToNED(const ECEF& ecef, const NEDFrame& frame)
{
    validateFinite(ecef.x_m, "ECEF::x_m");
    validateFinite(ecef.y_m, "ECEF::y_m");
    validateFinite(ecef.z_m, "ECEF::z_m");

    const ECEF origin = geodeticToECEF(frame.origin);
    const Matrix3 rotation = nedRotationFromECEF(frame);

    const Vector3 delta = Vector3{
        ecef.x_m - origin.x_m,
        ecef.y_m - origin.y_m,
        ecef.z_m - origin.z_m,
    };

    const Vector3 ned = rotation * delta;

    return NED{
        .north_m = ned.x,
        .east_m = ned.y,
        .down_m = ned.z,
    };
}

} // namespace geoframe::detail
