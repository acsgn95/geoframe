#pragma once

#include <geoframe/coordinate_types.hpp>
#include <geoframe/frame_types.hpp>

namespace geoframe::detail
{

[[nodiscard]] ECEF nedToECEF(const NED& ned, const NEDFrame& frame);

[[nodiscard]] NED ecefToNED(const ECEF& ecef, const NEDFrame& frame);

} // namespace geoframe::detail
