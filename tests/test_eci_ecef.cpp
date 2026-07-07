#include <gtest/gtest.h>

#include <chrono>
#include <cmath>

#include "transforms/eci_ecef.hpp"

using namespace geoframe;
using geoframe::detail::ecefToECI;
using geoframe::detail::eciToECEF;

namespace
{
constexpr double kToleranceM = 1e-6;

TimePoint someEpoch()
{
    return TimePoint{
        .value = std::chrono::system_clock::time_point{
            std::chrono::seconds{1'700'000'000}
        },
    };
}
} // namespace

TEST(ECIECEF, Roundtrip)
{
    const TimePoint epoch = someEpoch();
    const ECI original{.x_m = 7'000'000.0, .y_m = -1'200'000.0, .z_m = 500'000.0};

    const ECEF ecef = eciToECEF(original, epoch);
    const ECI roundtrip = ecefToECI(ecef, epoch);

    EXPECT_NEAR(roundtrip.x_m, original.x_m, kToleranceM);
    EXPECT_NEAR(roundtrip.y_m, original.y_m, kToleranceM);
    EXPECT_NEAR(roundtrip.z_m, original.z_m, kToleranceM);
}

TEST(ECIECEF, RotationPreservesMagnitude)
{
    const TimePoint epoch = someEpoch();
    const ECI original{.x_m = 7'000'000.0, .y_m = -1'200'000.0, .z_m = 500'000.0};

    const ECEF ecef = eciToECEF(original, epoch);

    const double originalMagnitude = std::sqrt(
        original.x_m * original.x_m + original.y_m * original.y_m
        + original.z_m * original.z_m
    );
    const double ecefMagnitude =
        std::sqrt(ecef.x_m * ecef.x_m + ecef.y_m * ecef.y_m + ecef.z_m * ecef.z_m);

    EXPECT_NEAR(ecefMagnitude, originalMagnitude, kToleranceM);
}

TEST(ECIECEF, ZAxisUnaffected)
{
    const TimePoint epoch = someEpoch();
    const ECI original{.x_m = 1000.0, .y_m = 2000.0, .z_m = 9999.0};

    const ECEF ecef = eciToECEF(original, epoch);

    EXPECT_NEAR(ecef.z_m, original.z_m, kToleranceM);
}

TEST(ECIECEF, DifferentEpochsProduceDifferentECEF)
{
    const TimePoint epoch1 = someEpoch();
    const TimePoint epoch2{.value = epoch1.value + std::chrono::hours(6)};

    const ECI original{.x_m = 7'000'000.0, .y_m = 0.0, .z_m = 0.0};

    const ECEF ecef1 = eciToECEF(original, epoch1);
    const ECEF ecef2 = eciToECEF(original, epoch2);

    const double diff = std::abs(ecef1.x_m - ecef2.x_m) + std::abs(ecef1.y_m - ecef2.y_m);
    EXPECT_GT(diff, 1.0);
}
