#include "eci_ecef.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

#include "../time/earth_rotation.hpp"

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

Matrix3 eciToECEFRotation(const TimePoint& epoch) noexcept
{
    const double theta = greenwichMeanSiderealTimeRad(epoch);
    const double c = std::cos(theta);
    const double s = std::sin(theta);

    return Matrix3{
        .m = {
            {c, s, 0.0},
            {-s, c, 0.0},
            {0.0, 0.0, 1.0},
        }
    };
}

ECEF eciToECEF(const ECI& eci, const TimePoint& epoch)
{
    validateFinite(eci.x_m, "ECI::x_m");
    validateFinite(eci.y_m, "ECI::y_m");
    validateFinite(eci.z_m, "ECI::z_m");

    const Matrix3 rotation = eciToECEFRotation(epoch);
    const Vector3 result =
        rotation * Vector3{eci.x_m, eci.y_m, eci.z_m};

    return ECEF{.x_m = result.x, .y_m = result.y, .z_m = result.z};
}

ECI ecefToECI(const ECEF& ecef, const TimePoint& epoch)
{
    validateFinite(ecef.x_m, "ECEF::x_m");
    validateFinite(ecef.y_m, "ECEF::y_m");
    validateFinite(ecef.z_m, "ECEF::z_m");

    const Matrix3 rotation = eciToECEFRotation(epoch).transposed();
    const Vector3 result =
        rotation * Vector3{ecef.x_m, ecef.y_m, ecef.z_m};

    return ECI{.x_m = result.x, .y_m = result.y, .z_m = result.z};
}

} // namespace geoframe::detail
