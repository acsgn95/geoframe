#include <gtest/gtest.h>

#include <geoframe/frame_types.hpp>

#include "transforms/geodetic_ecef.hpp"
#include "transforms/ned_ecef.hpp"

using namespace geoframe;
using geoframe::detail::ecefToNED;
using geoframe::detail::geodeticToECEF;
using geoframe::detail::nedToECEF;

namespace
{
constexpr double kToleranceM = 1e-6;

NEDFrame makeFrame()
{
    return NEDFrame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };
}
} // namespace

TEST(NEDECEF, OriginMapsToZero)
{
    const NEDFrame frame = makeFrame();
    const ECEF originECEF = geodeticToECEF(frame.origin);

    const NED ned = ecefToNED(originECEF, frame);

    EXPECT_NEAR(ned.north_m, 0.0, kToleranceM);
    EXPECT_NEAR(ned.east_m, 0.0, kToleranceM);
    EXPECT_NEAR(ned.down_m, 0.0, kToleranceM);
}

TEST(NEDECEF, Roundtrip)
{
    const NEDFrame frame = makeFrame();
    const NED original{.north_m = 321.0, .east_m = -654.0, .down_m = 12.0};

    const ECEF ecef = nedToECEF(original, frame);
    const NED roundtrip = ecefToNED(ecef, frame);

    EXPECT_NEAR(roundtrip.north_m, original.north_m, kToleranceM);
    EXPECT_NEAR(roundtrip.east_m, original.east_m, kToleranceM);
    EXPECT_NEAR(roundtrip.down_m, original.down_m, kToleranceM);
}

TEST(NEDECEF, PureDownDecreasesAltitude)
{
    const NEDFrame frame = makeFrame();
    const NED down{.north_m = 0.0, .east_m = 0.0, .down_m = 300.0};

    const ECEF ecef = nedToECEF(down, frame);
    const Geodetic geodetic = geoframe::detail::ecefToGeodetic(ecef);

    EXPECT_NEAR(geodetic.altitude_m, frame.origin.altitude_m - 300.0, 1e-3);
}
