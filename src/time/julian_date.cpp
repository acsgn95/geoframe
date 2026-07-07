#include "julian_date.hpp"

namespace geoframe::detail
{

namespace
{
// Julian Date of the Unix epoch, 1970-01-01T00:00:00 UTC.
constexpr double kJulianDateUnixEpoch = 2440587.5;
constexpr double kSecondsPerDay = 86400.0;
} // namespace

double julianDate(const TimePoint& time) noexcept
{
    const auto durationSinceEpoch = time.value.time_since_epoch();
    const double seconds =
        std::chrono::duration<double>(durationSinceEpoch).count();

    return kJulianDateUnixEpoch + seconds / kSecondsPerDay;
}

} // namespace geoframe::detail
