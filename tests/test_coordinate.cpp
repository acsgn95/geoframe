#include <gtest/gtest.h>

#include <chrono>
#include <cmath>

#include <geoframe/geoframe.hpp>

using namespace geoframe;

namespace
{
constexpr double kToleranceM = 1e-6;
constexpr double kAngleToleranceDeg = 1e-9;

Geodetic istanbul()
{
    return Geodetic{
        .latitude_deg = 41.0082,
        .longitude_deg = 28.9784,
        .altitude_m = 120.0,
    };
}
} // namespace

TEST(Coordinate, FromGeodeticECEFCanonical)
{
    const auto point = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});

    EXPECT_TRUE(point.isECEFCanonical());
    EXPECT_EQ(point.canonicalFrame(), FrameType::ECEF);

    const Geodetic roundtrip = point.toGeodetic();
    EXPECT_NEAR(roundtrip.latitude_deg, istanbul().latitude_deg, kAngleToleranceDeg);
    EXPECT_NEAR(roundtrip.longitude_deg, istanbul().longitude_deg, kAngleToleranceDeg);
    EXPECT_NEAR(roundtrip.altitude_m, istanbul().altitude_m, kToleranceM);
}

TEST(Coordinate, FromGeodeticENUCanonical)
{
    const ENUFrame frame{.origin = istanbul()};
    const auto point = Coordinate::FromGeodetic(istanbul(), frame);

    EXPECT_TRUE(point.isENUCanonical());
    EXPECT_EQ(point.canonicalFrame(), FrameType::ENU);

    const ENUFrame* storedFrame = point.tryGetENUFrame();
    ASSERT_NE(storedFrame, nullptr);
    EXPECT_NEAR(storedFrame->origin.latitude_deg, frame.origin.latitude_deg, 1e-12);

    EXPECT_EQ(point.tryGetNEDFrame(), nullptr);
    EXPECT_EQ(point.tryGetECIEpoch(), nullptr);
}

TEST(Coordinate, ConversionIndependentOfCanonicalStorage)
{
    const auto ecefCanonical = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});

    const ENUFrame enuFrame{.origin = istanbul()};
    const auto enuCanonical = Coordinate::FromGeodetic(istanbul(), enuFrame);

    const NEDFrame nedFrame{.origin = istanbul()};
    const auto nedCanonical = Coordinate::FromGeodetic(istanbul(), nedFrame);

    const Geodetic fromECEF = ecefCanonical.toGeodetic();
    const Geodetic fromENU = enuCanonical.toGeodetic();
    const Geodetic fromNED = nedCanonical.toGeodetic();

    EXPECT_NEAR(fromECEF.latitude_deg, fromENU.latitude_deg, 1e-9);
    EXPECT_NEAR(fromECEF.latitude_deg, fromNED.latitude_deg, 1e-9);
    EXPECT_NEAR(fromECEF.longitude_deg, fromENU.longitude_deg, 1e-9);
    EXPECT_NEAR(fromECEF.longitude_deg, fromNED.longitude_deg, 1e-9);
}

TEST(Coordinate, ToENUFromNonENUCanonical)
{
    const auto point = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});

    const ENUFrame frame{
        .origin = Geodetic{
            .latitude_deg = 41.0,
            .longitude_deg = 29.0,
            .altitude_m = 100.0,
        },
    };

    const auto result = point.toENU(frame);
    EXPECT_TRUE(std::isfinite(result.value.east_m));
    EXPECT_TRUE(std::isfinite(result.value.north_m));
    EXPECT_TRUE(std::isfinite(result.value.up_m));
}

TEST(Coordinate, ECIRequiresEpoch)
{
    const TimePoint epoch{.value = std::chrono::system_clock::now()};
    const auto point = Coordinate::FromGeodetic(istanbul(), epoch);

    EXPECT_TRUE(point.isECICanonical());
    const TimePoint* storedEpoch = point.tryGetECIEpoch();
    ASSERT_NE(storedEpoch, nullptr);
    EXPECT_EQ(*storedEpoch, epoch);

    const ECI eci = point.toECI(epoch);
    EXPECT_TRUE(std::isfinite(eci.x_m));
}

TEST(Coordinate, ECIDifferentTargetEpochGivesDifferentResult)
{
    const TimePoint epoch{.value = std::chrono::system_clock::now()};
    const auto point = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});

    const ECI eciNow = point.toECI(epoch);
    const TimePoint later{.value = epoch.value + std::chrono::hours(3)};
    const ECI eciLater = point.toECI(later);

    const double diff = std::abs(eciNow.x_m - eciLater.x_m)
        + std::abs(eciNow.y_m - eciLater.y_m);
    EXPECT_GT(diff, 1.0);
}

TEST(Coordinate, Canonicalization)
{
    const auto point = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});

    const ENUFrame frame{.origin = istanbul()};
    const auto local = point.canonicalized(frame);
    EXPECT_TRUE(local.isENUCanonical());

    const auto global = local.canonicalized(ECEFFrame{});
    EXPECT_TRUE(global.isECEFCanonical());

    const Geodetic originalGeodetic = point.toGeodetic();
    const Geodetic roundtripGeodetic = global.toGeodetic();
    EXPECT_NEAR(originalGeodetic.latitude_deg, roundtripGeodetic.latitude_deg, 1e-9);
    EXPECT_NEAR(originalGeodetic.longitude_deg, roundtripGeodetic.longitude_deg, 1e-9);
    EXPECT_NEAR(originalGeodetic.altitude_m, roundtripGeodetic.altitude_m, 1e-6);
}

TEST(Coordinate, CanonicalizationDoesNotMutateOriginal)
{
    const auto point = Coordinate::FromGeodetic(istanbul(), ECEFFrame{});
    ASSERT_TRUE(point.isECEFCanonical());

    const ENUFrame frame{.origin = istanbul()};
    [[maybe_unused]] const auto local = point.canonicalized(frame);

    EXPECT_TRUE(point.isECEFCanonical());
}
