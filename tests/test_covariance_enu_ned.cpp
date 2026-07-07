#include <gtest/gtest.h>

#include <geoframe/covariance.hpp>

using namespace geoframe;

namespace
{
constexpr double kTolerance = 1e-9;

Geodetic sharedOrigin()
{
    return Geodetic{.latitude_deg = 33.0, .longitude_deg = -118.0, .altitude_m = 0.0};
}
} // namespace

TEST(CovarianceTransform, ENUToNEDAndBackSameOrigin)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    const Covariance3 original(1.0, 0.5, 0.7, 2.0, 0.9, 3.0);

    const Covariance3 ned = transformCovariance(original, enuFrame, nedFrame);
    const Covariance3 roundtrip = transformCovariance(ned, nedFrame, enuFrame);

    EXPECT_NEAR(roundtrip.xx(), original.xx(), kTolerance);
    EXPECT_NEAR(roundtrip.xy(), original.xy(), kTolerance);
    EXPECT_NEAR(roundtrip.xz(), original.xz(), kTolerance);
    EXPECT_NEAR(roundtrip.yy(), original.yy(), kTolerance);
    EXPECT_NEAR(roundtrip.yz(), original.yz(), kTolerance);
    EXPECT_NEAR(roundtrip.zz(), original.zz(), kTolerance);
}

TEST(CovarianceTransform, ENUToNEDAxisMapping)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    // xx = East var, yy = North var, zz = Up var.
    const Covariance3 enuCovariance(1.0, 0.5, 0.7, 2.0, 0.9, 3.0);

    const Covariance3 ned = transformCovariance(enuCovariance, enuFrame, nedFrame);

    // NN = North var (enu.yy), EE = East var (enu.xx), DD = Up var (enu.zz).
    EXPECT_NEAR(ned.xx(), enuCovariance.yy(), kTolerance); // NN
    EXPECT_NEAR(ned.yy(), enuCovariance.xx(), kTolerance); // EE
    EXPECT_NEAR(ned.zz(), enuCovariance.zz(), kTolerance); // DD
}

TEST(CovarianceTransform, ENUToNEDCrossTermSigns)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    // East-North cross term unaffected; East/North-Up cross terms flip
    // sign because Down = -Up.
    const Covariance3 enuCovariance(1.0, 0.5, 0.7, 2.0, 0.9, 3.0);

    const Covariance3 ned = transformCovariance(enuCovariance, enuFrame, nedFrame);

    // NE (ned.xy) corresponds to EN (enu.xy) -- no sign flip, no vertical
    // axis involved.
    EXPECT_NEAR(ned.xy(), enuCovariance.xy(), kTolerance);

    // ND (ned.xz) corresponds to -NU (-enu.yz) -- sign flips.
    EXPECT_NEAR(ned.xz(), -enuCovariance.yz(), kTolerance);

    // ED (ned.yz) corresponds to -EU (-enu.xz) -- sign flips.
    EXPECT_NEAR(ned.yz(), -enuCovariance.xz(), kTolerance);
}

TEST(CovarianceTransform, IsotropicUnaffectedByAxisMapping)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    const NEDFrame nedFrame{.origin = sharedOrigin()};

    const Covariance3 isotropic(5.0, 0.0, 0.0, 5.0, 0.0, 5.0);

    const Covariance3 ned = transformCovariance(isotropic, enuFrame, nedFrame);

    EXPECT_NEAR(ned.xx(), 5.0, kTolerance);
    EXPECT_NEAR(ned.yy(), 5.0, kTolerance);
    EXPECT_NEAR(ned.zz(), 5.0, kTolerance);
    EXPECT_NEAR(ned.xy(), 0.0, kTolerance);
    EXPECT_NEAR(ned.xz(), 0.0, kTolerance);
    EXPECT_NEAR(ned.yz(), 0.0, kTolerance);
}

TEST(CovarianceTransform, DifferentOriginsStillRoundtrip)
{
    const ENUFrame enuFrame{.origin = sharedOrigin()};
    Geodetic otherOrigin = sharedOrigin();
    otherOrigin.longitude_deg += 2.0;
    const NEDFrame nedFrame{.origin = otherOrigin};

    const Covariance3 original(1.0, 0.2, -0.1, 2.0, 0.3, 1.5);

    const Covariance3 ned = transformCovariance(original, enuFrame, nedFrame);
    const Covariance3 roundtrip = transformCovariance(ned, nedFrame, enuFrame);

    EXPECT_NEAR(roundtrip.trace(), original.trace(), 1e-6);
}
