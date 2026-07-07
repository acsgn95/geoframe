#pragma once

#include <chrono>

namespace geoframe
{

/// A point in time used to associate ECI coordinates with an epoch.
///
/// GeoFrame treats the stored time_point as UTC. This is a simplification:
/// see docs/ECI_AND_TIME.md for the limitations of this model (no UT1/TAI/TT
/// distinction, no leap-second modeling beyond what std::chrono provides).
struct TimePoint
{
    std::chrono::system_clock::time_point value;

    [[nodiscard]] friend constexpr bool operator==(
        const TimePoint& lhs,
        const TimePoint& rhs
    ) noexcept
    {
        return lhs.value == rhs.value;
    }
};

} // namespace geoframe
