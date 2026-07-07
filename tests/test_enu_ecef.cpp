#include <gtest/gtest.h>

#include <cmath>

#include <geoframe/frame_types.hpp>

#include "transforms/enu_ecef.hpp"
#include "transforms/geodetic_ecef.hpp"

using namespace geoframe;
using geoframe::detail::ecefToENU;
using geoframe::detail::enuToECEF;
using geoframe::detail::geodeticToECEF;

namespace
{
constexpr double kToleranceM = 1e-6;

ENUFrame makeFrame()
{
    return ENUFrame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };
}
} // namespace

TEST(ENUECEF, OriginMapsToZero)
{
    const ENUFrame frame = makeFrame();
    const ECEF originECEF = geodeticToECEF(frame.origin);

    const ENU enu = ecefToENU(originECEF, frame);

    EXPECT_NEAR(enu.east_m, 0.0, kToleranceM);
    EXPECT_NEAR(enu.north_m, 0.0, kToleranceM);
    EXPECT_NEAR(enu.up_m, 0.0, kToleranceM);
}

TEST(ENUECEF, Roundtrip)
{
    const ENUFrame frame = makeFrame();
    const ENU original{.east_m = 1234.5, .north_m = -678.9, .up_m = 42.0};

    const ECEF ecef = enuToECEF(original, frame);
    const ENU roundtrip = ecefToENU(ecef, frame);

    EXPECT_NEAR(roundtrip.east_m, original.east_m, kToleranceM);
    EXPECT_NEAR(roundtrip.north_m, original.north_m, kToleranceM);
    EXPECT_NEAR(roundtrip.up_m, original.up_m, kToleranceM);
}

TEST(ENUECEF, PureUpIncreasesAltitude)
{
    const ENUFrame frame = makeFrame();
    const ENU up{.east_m = 0.0, .north_m = 0.0, .up_m = 500.0};

    const ECEF ecef = enuToECEF(up, frame);
    const Geodetic geodetic = geoframe::detail::ecefToGeodetic(ecef);

    EXPECT_NEAR(geodetic.altitude_m, frame.origin.altitude_m + 500.0, 1e-3);
    EXPECT_NEAR(geodetic.latitude_deg, frame.origin.latitude_deg, 1e-6);
    EXPECT_NEAR(geodetic.longitude_deg, frame.origin.longitude_deg, 1e-6);
}

TEST(ENUECEF, DifferentOriginsProduceDifferentResults)
{
    const ENUFrame frameA = makeFrame();
    ENUFrame frameB = makeFrame();
    frameB.origin.latitude_deg = 42.0;

    const ENU value{.east_m = 100.0, .north_m = 100.0, .up_m = 0.0};

    const ECEF ecefA = enuToECEF(value, frameA);
    const ECEF ecefB = enuToECEF(value, frameB);

    EXPECT_GT(
        std::abs(ecefA.x_m - ecefB.x_m) + std::abs(ecefA.y_m - ecefB.y_m)
            + std::abs(ecefA.z_m - ecefB.z_m),
        1.0
    );
}
