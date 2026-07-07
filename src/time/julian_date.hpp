#pragma once

#include <geoframe/time.hpp>

namespace geoframe::detail
{

/// Julian Date corresponding to `time`, treating the stored
/// system_clock::time_point as UTC (see docs/ECI_AND_TIME.md for the
/// simplifications this implies -- no leap-second table beyond what
/// std::chrono provides, no UT1/TAI distinction).
[[nodiscard]] double julianDate(const TimePoint& time) noexcept;

} // namespace geoframe::detail
