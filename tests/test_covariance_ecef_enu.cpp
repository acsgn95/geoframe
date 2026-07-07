#include <gtest/gtest.h>

#include <cmath>

#include <geoframe/covariance.hpp>

using namespace geoframe;

namespace
{
constexpr double kTolerance = 1e-6;

ENUFrame makeFrame()
{
    return ENUFrame{
        .origin = Geodetic{.latitude_deg = 25.0, .longitude_deg = 45.0, .altitude_m = 0.0},
    };
}
} // namespace

TEST(CovarianceTransform, ECEFToENUAndBack)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 original(4.0, 0.5, -0.3, 3.0, 0.2, 2.0);

    const Covariance3 enu = transformCovariance(original, ECEFFrame{}, frame);
    const Covariance3 roundtrip = transformCovariance(enu, frame, ECEFFrame{});

    EXPECT_NEAR(roundtrip.xx(), original.xx(), kTolerance);
    EXPECT_NEAR(roundtrip.xy(), original.xy(), kTolerance);
    EXPECT_NEAR(roundtrip.xz(), original.xz(), kTolerance);
    EXPECT_NEAR(roundtrip.yy(), original.yy(), kTolerance);
    EXPECT_NEAR(roundtrip.yz(), original.yz(), kTolerance);
    EXPECT_NEAR(roundtrip.zz(), original.zz(), kTolerance);
}

TEST(CovarianceTransform, IsotropicPreservedUnderRotation)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 isotropic(9.0, 0.0, 0.0, 9.0, 0.0, 9.0);

    const Covariance3 enu = transformCovariance(isotropic, ECEFFrame{}, frame);

    EXPECT_NEAR(enu.xx(), 9.0, kTolerance);
    EXPECT_NEAR(enu.yy(), 9.0, kTolerance);
    EXPECT_NEAR(enu.zz(), 9.0, kTolerance);
    EXPECT_NEAR(enu.xy(), 0.0, kTolerance);
    EXPECT_NEAR(enu.xz(), 0.0, kTolerance);
    EXPECT_NEAR(enu.yz(), 0.0, kTolerance);
}

TEST(CovarianceTransform, TracePreservedUnderPureRotation)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 original(4.0, 1.0, -0.5, 3.0, 0.8, 2.0);

    const Covariance3 enu = transformCovariance(original, ECEFFrame{}, frame);

    EXPECT_NEAR(enu.trace(), original.trace(), kTolerance);
}

TEST(CovarianceTransform, DeterminantPreservedUnderPureRotation)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 original(4.0, 1.0, -0.5, 3.0, 0.8, 2.0);

    const Covariance3 enu = transformCovariance(original, ECEFFrame{}, frame);

    EXPECT_NEAR(enu.determinant(), original.determinant(), 1e-3);
}

TEST(CovarianceTransform, SymmetryPreserved)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 original(4.0, 1.0, -0.5, 3.0, 0.8, 2.0);

    const Covariance3 enu = transformCovariance(original, ECEFFrame{}, frame);

    // Covariance3 is symmetric by construction; verifying at() mirrors.
    EXPECT_DOUBLE_EQ(enu.at(0, 1), enu.at(1, 0));
    EXPECT_DOUBLE_EQ(enu.at(0, 2), enu.at(2, 0));
    EXPECT_DOUBLE_EQ(enu.at(1, 2), enu.at(2, 1));
}

TEST(CovarianceTransform, DiagonalsRemainNonNegativeForPSDInput)
{
    const ENUFrame frame = makeFrame();
    const Covariance3 original(4.0, 1.0, -0.5, 3.0, 0.8, 2.0);
    ASSERT_TRUE(original.isPositiveSemiDefinite());

    const Covariance3 enu = transformCovariance(original, ECEFFrame{}, frame);

    EXPECT_GE(enu.xx(), -1e-9);
    EXPECT_GE(enu.yy(), -1e-9);
    EXPECT_GE(enu.zz(), -1e-9);
    EXPECT_TRUE(enu.isPositiveSemiDefinite(1e-6));
}

TEST(CovarianceTransform, CombinedCoordinateAndCovarianceTransform)
{
    const ENUFrame frame = makeFrame();
    const ECEF ecef{.x_m = 4'000'000.0, .y_m = 4'000'000.0, .z_m = 2'500'000.0};
    const Covariance3 covariance(1.0, 0.0, 0.0, 1.0, 0.0, 1.0);

    const CoordinateWithCovariance<ECEF> input{.value = ecef, .covariance = covariance};

    const auto result = transformToENU(input, frame);

    EXPECT_TRUE(std::isfinite(result.coordinate.value.east_m));
    EXPECT_NEAR(result.coordinate.covariance.trace(), covariance.trace(), kTolerance);

    const auto back = transformToECEF(result.coordinate, frame);
    EXPECT_NEAR(back.value.x_m, ecef.x_m, kTolerance);
    EXPECT_NEAR(back.value.y_m, ecef.y_m, kTolerance);
    EXPECT_NEAR(back.value.z_m, ecef.z_m, kTolerance);
}
