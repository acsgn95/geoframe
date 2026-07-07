#include "enu_ecef.hpp"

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

ECEF enuToECEF(const ENU& enu, const ENUFrame& frame)
{
    validateFinite(enu.east_m, "ENU::east_m");
    validateFinite(enu.north_m, "ENU::north_m");
    validateFinite(enu.up_m, "ENU::up_m");

    const ECEF origin = geodeticToECEF(frame.origin);
    const Matrix3 rotation = enuRotationFromECEF(frame);

    const Vector3 deltaECEF =
        rotation.transposed()
        * Vector3{enu.east_m, enu.north_m, enu.up_m};

    return ECEF{
        .x_m = origin.x_m + deltaECEF.x,
        .y_m = origin.y_m + deltaECEF.y,
        .z_m = origin.z_m + deltaECEF.z,
    };
}

ENU ecefToENU(const ECEF& ecef, const ENUFrame& frame)
{
    validateFinite(ecef.x_m, "ECEF::x_m");
    validateFinite(ecef.y_m, "ECEF::y_m");
    validateFinite(ecef.z_m, "ECEF::z_m");

    const ECEF origin = geodeticToECEF(frame.origin);
    const Matrix3 rotation = enuRotationFromECEF(frame);

    const Vector3 delta = Vector3{
        ecef.x_m - origin.x_m,
        ecef.y_m - origin.y_m,
        ecef.z_m - origin.z_m,
    };

    const Vector3 enu = rotation * delta;

    return ENU{
        .east_m = enu.x,
        .north_m = enu.y,
        .up_m = enu.z,
    };
}

} // namespace geoframe::detail
