#include "earth_rotation.hpp"

#include <cmath>

#include "../detail/angles.hpp"
#include "julian_date.hpp"

namespace geoframe::detail
{

namespace
{
constexpr double kJulianDateJ2000 = 2451545.0;
constexpr double kDaysPerJulianCentury = 36525.0;
} // namespace

double greenwichMeanSiderealTimeRad(const TimePoint& epoch) noexcept
{
    const double jd = julianDate(epoch);
    const double t = (jd - kJulianDateJ2000) / kDaysPerJulianCentury;

    // IAU 1982 GMST polynomial, degrees.
    double gmstDeg = 280.46061837 + 360.98564736629 * (jd - kJulianDateJ2000)
        + 0.000387933 * t * t - (t * t * t) / 38710000.0;

    gmstDeg = std::fmod(gmstDeg, 360.0);
    if (gmstDeg < 0.0)
    {
        gmstDeg += 360.0;
    }

    return gmstDeg * kPi / 180.0;
}

} // namespace geoframe::detail
