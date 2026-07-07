#include <geoframe/coordinate.hpp>

#include <variant>

#include "local_frame/local_frame_assessment.hpp"
#include "transforms/eci_ecef.hpp"
#include "transforms/enu_ecef.hpp"
#include "transforms/geodetic_ecef.hpp"
#include "transforms/ned_ecef.hpp"

namespace geoframe
{

Coordinate::Coordinate(CanonicalCoordinate canonical)
    : canonical_(std::move(canonical))
{
}

// -- Construction ---------------------------------------------------------

Coordinate Coordinate::FromGeodetic(const Geodetic& coordinate, ECEFFrame)
{
    return Coordinate(detail::geodeticToECEF(coordinate));
}

Coordinate Coordinate::FromGeodetic(
    const Geodetic& coordinate,
    const ENUFrame& frame
)
{
    const ECEF ecef = detail::geodeticToECEF(coordinate);
    const ENU enu = detail::ecefToENU(ecef, frame);
    return Coordinate(ENUCoordinate{.value = enu, .frame = frame});
}

Coordinate Coordinate::FromGeodetic(
    const Geodetic& coordinate,
    const NEDFrame& frame
)
{
    const ECEF ecef = detail::geodeticToECEF(coordinate);
    const NED ned = detail::ecefToNED(ecef, frame);
    return Coordinate(NEDCoordinate{.value = ned, .frame = frame});
}

Coordinate Coordinate::FromGeodetic(
    const Geodetic& coordinate,
    const TimePoint& epoch
)
{
    const ECEF ecef = detail::geodeticToECEF(coordinate);
    const ECI eci = detail::ecefToECI(ecef, epoch);
    return Coordinate(ECICoordinate{.value = eci, .epoch = epoch});
}

Coordinate Coordinate::FromECEF(const ECEF& coordinate, ECEFFrame)
{
    return Coordinate(coordinate);
}

Coordinate Coordinate::FromECEF(
    const ECEF& coordinate,
    const ENUFrame& frame
)
{
    const ENU enu = detail::ecefToENU(coordinate, frame);
    return Coordinate(ENUCoordinate{.value = enu, .frame = frame});
}

Coordinate Coordinate::FromECEF(
    const ECEF& coordinate,
    const NEDFrame& frame
)
{
    const NED ned = detail::ecefToNED(coordinate, frame);
    return Coordinate(NEDCoordinate{.value = ned, .frame = frame});
}

Coordinate Coordinate::FromENU(const ENU& coordinate, const ENUFrame& frame)
{
    return Coordinate(ENUCoordinate{.value = coordinate, .frame = frame});
}

Coordinate Coordinate::FromNED(const NED& coordinate, const NEDFrame& frame)
{
    return Coordinate(NEDCoordinate{.value = coordinate, .frame = frame});
}

Coordinate Coordinate::FromECI(const ECI& coordinate, const TimePoint& epoch)
{
    return Coordinate(ECICoordinate{.value = coordinate, .epoch = epoch});
}

// -- Conversion -------------------------------------------------------------

ECEF Coordinate::toECEF() const
{
    return std::visit(
        [](const auto& canonical) -> ECEF
        {
            using T = std::decay_t<decltype(canonical)>;
            if constexpr (std::is_same_v<T, ECEF>)
            {
                return canonical;
            }
            else if constexpr (std::is_same_v<T, ENUCoordinate>)
            {
                return detail::enuToECEF(canonical.value, canonical.frame);
            }
            else if constexpr (std::is_same_v<T, NEDCoordinate>)
            {
                return detail::nedToECEF(canonical.value, canonical.frame);
            }
            else // ECICoordinate
            {
                return detail::eciToECEF(canonical.value, canonical.epoch);
            }
        },
        canonical_
    );
}

Geodetic Coordinate::toGeodetic() const
{
    return detail::ecefToGeodetic(toECEF());
}

LocalTransformResult<ENU> Coordinate::toENU(const ENUFrame& frame) const
{
    const ECEF ecef = toECEF();
    const ENU enu = detail::ecefToENU(ecef, frame);
    const LocalFrameAssessment assessment = detail::assessLocalFrame(
        enu.east_m,
        enu.north_m,
        enu.up_m,
        frame.origin.latitude_deg,
        frame.validity_policy
    );
    return LocalTransformResult<ENU>{.value = enu, .assessment = assessment};
}

LocalTransformResult<NED> Coordinate::toNED(const NEDFrame& frame) const
{
    const ECEF ecef = toECEF();
    const NED ned = detail::ecefToNED(ecef, frame);
    const LocalFrameAssessment assessment = detail::assessLocalFrame(
        ned.north_m,
        ned.east_m,
        ned.down_m,
        frame.origin.latitude_deg,
        frame.validity_policy
    );
    return LocalTransformResult<NED>{.value = ned, .assessment = assessment};
}

ECI Coordinate::toECI(const TimePoint& epoch) const
{
    return detail::ecefToECI(toECEF(), epoch);
}

// -- Canonical frame inspection --------------------------------------------

FrameType Coordinate::canonicalFrame() const noexcept
{
    return std::visit(
        [](const auto& canonical) -> FrameType
        {
            using T = std::decay_t<decltype(canonical)>;
            if constexpr (std::is_same_v<T, ECEF>)
            {
                return FrameType::ECEF;
            }
            else if constexpr (std::is_same_v<T, ENUCoordinate>)
            {
                return FrameType::ENU;
            }
            else if constexpr (std::is_same_v<T, NEDCoordinate>)
            {
                return FrameType::NED;
            }
            else
            {
                return FrameType::ECI;
            }
        },
        canonical_
    );
}

bool Coordinate::isECEFCanonical() const noexcept
{
    return std::holds_alternative<ECEF>(canonical_);
}

bool Coordinate::isENUCanonical() const noexcept
{
    return std::holds_alternative<ENUCoordinate>(canonical_);
}

bool Coordinate::isNEDCanonical() const noexcept
{
    return std::holds_alternative<NEDCoordinate>(canonical_);
}

bool Coordinate::isECICanonical() const noexcept
{
    return std::holds_alternative<ECICoordinate>(canonical_);
}

const ENUFrame* Coordinate::tryGetENUFrame() const noexcept
{
    const auto* enu = std::get_if<ENUCoordinate>(&canonical_);
    return enu != nullptr ? &enu->frame : nullptr;
}

const NEDFrame* Coordinate::tryGetNEDFrame() const noexcept
{
    const auto* ned = std::get_if<NEDCoordinate>(&canonical_);
    return ned != nullptr ? &ned->frame : nullptr;
}

const TimePoint* Coordinate::tryGetECIEpoch() const noexcept
{
    const auto* eci = std::get_if<ECICoordinate>(&canonical_);
    return eci != nullptr ? &eci->epoch : nullptr;
}

// -- Canonicalization ---------------------------------------------------

Coordinate Coordinate::canonicalized(ECEFFrame) const
{
    return Coordinate(toECEF());
}

Coordinate Coordinate::canonicalized(const ENUFrame& frame) const
{
    const ENU enu = detail::ecefToENU(toECEF(), frame);
    return Coordinate(ENUCoordinate{.value = enu, .frame = frame});
}

Coordinate Coordinate::canonicalized(const NEDFrame& frame) const
{
    const NED ned = detail::ecefToNED(toECEF(), frame);
    return Coordinate(NEDCoordinate{.value = ned, .frame = frame});
}

Coordinate Coordinate::canonicalizedECI(const TimePoint& epoch) const
{
    const ECI eci = detail::ecefToECI(toECEF(), epoch);
    return Coordinate(ECICoordinate{.value = eci, .epoch = epoch});
}

} // namespace geoframe
