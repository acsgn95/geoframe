#include <gtest/gtest.h>

#include <cmath>

#include <geoframe/covariance.hpp>

using namespace geoframe;

namespace
{
constexpr double kTolerance = 1e-6;

NEDFrame makeFrame()
{
    return NEDFrame{
        .origin = Geodetic{.latitude_deg = -20.0, .longitude_deg = 150.0, .altitude_m = 0.0},
    };
}
} // namespace

TEST(CovarianceTransform, ECEFToNEDAndBack)
{
    const NEDFrame frame = makeFrame();
    const Covariance3 original(5.0, 0.4, -0.2, 2.5, 0.6, 1.5);

    const Covariance3 ned = transformCovariance(original, ECEFFrame{}, frame);
    const Covariance3 roundtrip = transformCovariance(ned, frame, ECEFFrame{});

    EXPECT_NEAR(roundtrip.xx(), original.xx(), kTolerance);
    EXPECT_NEAR(roundtrip.xy(), original.xy(), kTolerance);
    EXPECT_NEAR(roundtrip.xz(), original.xz(), kTolerance);
    EXPECT_NEAR(roundtrip.yy(), original.yy(), kTolerance);
    EXPECT_NEAR(roundtrip.yz(), original.yz(), kTolerance);
    EXPECT_NEAR(roundtrip.zz(), original.zz(), kTolerance);
}

TEST(CovarianceTransform, IsotropicPreservedNED)
{
    const NEDFrame frame = makeFrame();
    const Covariance3 isotropic(7.0, 0.0, 0.0, 7.0, 0.0, 7.0);

    const Covariance3 ned = transformCovariance(isotropic, ECEFFrame{}, frame);

    EXPECT_NEAR(ned.xx(), 7.0, kTolerance);
    EXPECT_NEAR(ned.yy(), 7.0, kTolerance);
    EXPECT_NEAR(ned.zz(), 7.0, kTolerance);
    EXPECT_NEAR(ned.xy(), 0.0, kTolerance);
    EXPECT_NEAR(ned.xz(), 0.0, kTolerance);
    EXPECT_NEAR(ned.yz(), 0.0, kTolerance);
}

TEST(CovarianceTransform, TracePreservedNED)
{
    const NEDFrame frame = makeFrame();
    const Covariance3 original(5.0, 0.4, -0.2, 2.5, 0.6, 1.5);

    const Covariance3 ned = transformCovariance(original, ECEFFrame{}, frame);

    EXPECT_NEAR(ned.trace(), original.trace(), kTolerance);
}

TEST(CovarianceTransform, CombinedCoordinateAndCovarianceTransformNED)
{
    const NEDFrame frame = makeFrame();
    const ECEF ecef{.x_m = -3'000'000.0, .y_m = 1'700'000.0, .z_m = -2'100'000.0};
    const Covariance3 covariance(2.0, 0.0, 0.0, 2.0, 0.0, 2.0);

    const CoordinateWithCovariance<ECEF> input{.value = ecef, .covariance = covariance};

    const auto result = transformToNED(input, frame);

    EXPECT_TRUE(std::isfinite(result.coordinate.value.north_m));
    EXPECT_NEAR(result.coordinate.covariance.trace(), covariance.trace(), kTolerance);

    const auto back = transformToECEF(result.coordinate, frame);
    EXPECT_NEAR(back.value.x_m, ecef.x_m, kTolerance);
    EXPECT_NEAR(back.value.y_m, ecef.y_m, kTolerance);
    EXPECT_NEAR(back.value.z_m, ecef.z_m, kTolerance);
}
