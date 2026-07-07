#pragma once

#include <geoframe/coordinate_types.hpp>
#include <geoframe/frame_types.hpp>

namespace geoframe::detail
{

[[nodiscard]] ECEF enuToECEF(const ENU& enu, const ENUFrame& frame);

[[nodiscard]] ENU ecefToENU(const ECEF& ecef, const ENUFrame& frame);

} // namespace geoframe::detail
