#include <gtest/gtest.h>

#include <cmath>

#include <geoframe/frame_types.hpp>

#include "transforms/enu_ecef.hpp"
#include "transforms/ned_ecef.hpp"

using namespace geoframe;
using geoframe::detail::ecefToENU;
using geoframe::detail::ecefToNED;
using geoframe::detail::enuToECEF;
using geoframe::detail::nedToECEF;

namespace
{
constexpr double kToleranceM = 1e-6;

Geodetic sharedOrigin()
{
    return Geodetic{
        .latitude_deg = 35.0,
        .longitude_deg = -10.0,
        .altitude_m = 50.0,
    };
}
} // namespace

TEST(ENUNED, SameOriginAxisPermutation)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    const ENU enu{.east_m = 10.0, .north_m = 20.0, .up_m = 30.0};

    const NED expected{
        .north_m = enu.north_m,
        .east_m = enu.east_m,
        .down_m = -enu.up_m,
    };

    const ECEF ecef = enuToECEF(enu, enuFrame);
    const NED actual = ecefToNED(ecef, nedFrame);

    EXPECT_NEAR(actual.north_m, expected.north_m, kToleranceM);
    EXPECT_NEAR(actual.east_m, expected.east_m, kToleranceM);
    EXPECT_NEAR(actual.down_m, expected.down_m, kToleranceM);
}

TEST(ENUNED, RoundtripThroughBothFrames)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    const ENU original{.east_m = -55.0, .north_m = 88.0, .up_m = 5.0};

    const ECEF ecef1 = enuToECEF(original, enuFrame);
    const NED ned = ecefToNED(ecef1, nedFrame);
    const ECEF ecef2 = nedToECEF(ned, nedFrame);
    const ENU roundtrip = ecefToENU(ecef2, enuFrame);

    EXPECT_NEAR(roundtrip.east_m, original.east_m, kToleranceM);
    EXPECT_NEAR(roundtrip.north_m, original.north_m, kToleranceM);
    EXPECT_NEAR(roundtrip.up_m, original.up_m, kToleranceM);
}

TEST(ENUNED, DifferentOriginsRequireECEFComposition)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    Geodetic otherOrigin = sharedOrigin();
    otherOrigin.latitude_deg += 1.0;
    const NEDFrame nedFrame{.origin = otherOrigin};

    const ENU enu{.east_m = 10.0, .north_m = 20.0, .up_m = 30.0};

    const NED naivePermutation{
        .north_m = enu.north_m,
        .east_m = enu.east_m,
        .down_m = -enu.up_m,
    };

    const ECEF ecef = enuToECEF(enu, enuFrame);
    const NED actual = ecefToNED(ecef, nedFrame);

    // With differing origins the naive axis permutation must NOT match;
    // the result has to come from full ECEF composition.
    const double diff = std::abs(actual.north_m - naivePermutation.north_m)
        + std::abs(actual.east_m - naivePermutation.east_m)
        + std::abs(actual.down_m - naivePermutation.down_m);
    EXPECT_GT(diff, 1.0);
}
