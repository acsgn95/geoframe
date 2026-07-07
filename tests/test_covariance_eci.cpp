#include <gtest/gtest.h>

#include <chrono>
#include <cmath>

#include <geoframe/covariance.hpp>

using namespace geoframe;

namespace
{
constexpr double kTolerance = 1e-6;

TimePoint someEpoch()
{
    return TimePoint{
        .value = std::chrono::system_clock::time_point{
            std::chrono::seconds{1'650'000'000}
        },
    };
}
} // namespace

TEST(CovarianceTransform, ECEFToECIAndBack)
{
    const TimePoint epoch = someEpoch();
    const Covariance3 original(3.0, 0.3, -0.2, 2.0, 0.4, 1.0);

    const Covariance3 eci = transformCovariance(original, ECEFFrame{}, epoch);
    const Covariance3 roundtrip = transformCovariance(eci, epoch, ECEFFrame{});

    EXPECT_NEAR(roundtrip.xx(), original.xx(), kTolerance);
    EXPECT_NEAR(roundtrip.xy(), original.xy(), kTolerance);
    EXPECT_NEAR(roundtrip.xz(), original.xz(), kTolerance);
    EXPECT_NEAR(roundtrip.yy(), original.yy(), kTolerance);
    EXPECT_NEAR(roundtrip.yz(), original.yz(), kTolerance);
    EXPECT_NEAR(roundtrip.zz(), original.zz(), kTolerance);
}

TEST(CovarianceTransform, IsotropicPreservedECI)
{
    const TimePoint epoch = someEpoch();
    const Covariance3 isotropic(6.0, 0.0, 0.0, 6.0, 0.0, 6.0);

    const Covariance3 eci = transformCovariance(isotropic, ECEFFrame{}, epoch);

    EXPECT_NEAR(eci.xx(), 6.0, kTolerance);
    EXPECT_NEAR(eci.yy(), 6.0, kTolerance);
    EXPECT_NEAR(eci.zz(), 6.0, kTolerance);
    EXPECT_NEAR(eci.xy(), 0.0, kTolerance);
    EXPECT_NEAR(eci.xz(), 0.0, kTolerance);
    EXPECT_NEAR(eci.yz(), 0.0, kTolerance);
}

TEST(CovarianceTransform, ZComponentUnaffected)
{
    const TimePoint epoch = someEpoch();
    const Covariance3 original(3.0, 0.0, 0.5, 2.0, 0.6, 4.0);

    const Covariance3 eci = transformCovariance(original, ECEFFrame{}, epoch);

    EXPECT_NEAR(eci.zz(), original.zz(), kTolerance);
}

TEST(CovarianceTransform, TracePreservedECI)
{
    const TimePoint epoch = someEpoch();
    const Covariance3 original(3.0, 0.3, -0.2, 2.0, 0.4, 1.0);

    const Covariance3 eci = transformCovariance(original, ECEFFrame{}, epoch);

    EXPECT_NEAR(eci.trace(), original.trace(), kTolerance);
}

TEST(CovarianceTransform, CombinedTransformToECIAndBack)
{
    const TimePoint epoch = someEpoch();
    const ECEF ecef{.x_m = 5'000'000.0, .y_m = 2'000'000.0, .z_m = 3'000'000.0};
    const Covariance3 covariance(1.0, 0.0, 0.0, 1.0, 0.0, 1.0);

    const CoordinateWithCovariance<ECEF> input{.value = ecef, .covariance = covariance};

    const auto eci = transformToECI(input, epoch);
    EXPECT_TRUE(std::isfinite(eci.value.x_m));
    EXPECT_NEAR(eci.covariance.trace(), covariance.trace(), kTolerance);

    const auto back = transformToECEF(eci, epoch);
    EXPECT_NEAR(back.value.x_m, ecef.x_m, kTolerance);
    EXPECT_NEAR(back.value.y_m, ecef.y_m, kTolerance);
    EXPECT_NEAR(back.value.z_m, ecef.z_m, kTolerance);
    EXPECT_NEAR(back.covariance.trace(), covariance.trace(), kTolerance);
}
