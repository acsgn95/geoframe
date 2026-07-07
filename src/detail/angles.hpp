#pragma once

namespace geoframe::detail
{

inline constexpr double kPi = 3.14159265358979323846;

[[nodiscard]] constexpr double toRadians(double degrees) noexcept
{
    return degrees * kPi / 180.0;
}

[[nodiscard]] constexpr double toDegrees(double radians) noexcept
{
    return radians * 180.0 / kPi;
}

} // namespace geoframe::detail
