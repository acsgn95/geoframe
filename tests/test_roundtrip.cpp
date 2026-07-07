#include <gtest/gtest.h>

#include <chrono>

#include <geoframe/geoframe.hpp>

using namespace geoframe;

TEST(Roundtrip, GeodeticECEFGeodetic)
{
    const Geodetic original{
        .latitude_deg = 12.34,
        .longitude_deg = -56.78,
        .altitude_m = 250.0,
    };

    const auto point = Coordinate::FromGeodetic(original, ECEFFrame{});
    const Geodetic roundtrip = point.toGeodetic();

    EXPECT_NEAR(roundtrip.latitude_deg, original.latitude_deg, 1e-9);
    EXPECT_NEAR(roundtrip.longitude_deg, original.longitude_deg, 1e-9);
    EXPECT_NEAR(roundtrip.altitude_m, original.altitude_m, 1e-6);
}

TEST(Roundtrip, ENUECEFENU)
{
    const ENUFrame frame{
        .origin = Geodetic{.latitude_deg = 10.0, .longitude_deg = 20.0, .altitude_m = 30.0},
    };
    const ENU original{.east_m = 111.0, .north_m = -222.0, .up_m = 33.0};

    const auto point = Coordinate::FromENU(original, frame);
    const ENU roundtrip = point.toENU(frame).value;

    EXPECT_NEAR(roundtrip.east_m, original.east_m, 1e-6);
    EXPECT_NEAR(roundtrip.north_m, original.north_m, 1e-6);
    EXPECT_NEAR(roundtrip.up_m, original.up_m, 1e-6);
}

TEST(Roundtrip, NEDECEFNED)
{
    const NEDFrame frame{
        .origin = Geodetic{.latitude_deg = -10.0, .longitude_deg = -20.0, .altitude_m = 5.0},
    };
    const NED original{.north_m = 45.0, .east_m = -67.0, .down_m = 8.0};

    const auto point = Coordinate::FromNED(original, frame);
    const NED roundtrip = point.toNED(frame).value;

    EXPECT_NEAR(roundtrip.north_m, original.north_m, 1e-6);
    EXPECT_NEAR(roundtrip.east_m, original.east_m, 1e-6);
    EXPECT_NEAR(roundtrip.down_m, original.down_m, 1e-6);
}

TEST(Roundtrip, ENUECEFNEDECEFENU)
{
    const Geodetic origin{.latitude_deg = 5.0, .longitude_deg = 15.0, .altitude_m = 0.0};
    const ENUFrame enuFrame{.origin = origin};
    const NEDFrame nedFrame{.origin = origin};

    const ENU original{.east_m = 900.0, .north_m = -450.0, .up_m = 20.0};

    const auto point = Coordinate::FromENU(original, enuFrame);
    const NED ned = point.toNED(nedFrame).value;

    const auto nedPoint = Coordinate::FromNED(ned, nedFrame);
    const ENU roundtrip = nedPoint.toENU(enuFrame).value;

    EXPECT_NEAR(roundtrip.east_m, original.east_m, 1e-6);
    EXPECT_NEAR(roundtrip.north_m, original.north_m, 1e-6);
    EXPECT_NEAR(roundtrip.up_m, original.up_m, 1e-6);
}

TEST(Roundtrip, ECIECEFECI)
{
    const TimePoint epoch{.value = std::chrono::system_clock::now()};
    const ECI original{.x_m = 6'800'000.0, .y_m = 100'000.0, .z_m = -200'000.0};

    const auto point = Coordinate::FromECI(original, epoch);
    const ECI roundtrip = point.toECI(epoch);

    EXPECT_NEAR(roundtrip.x_m, original.x_m, 1e-6);
    EXPECT_NEAR(roundtrip.y_m, original.y_m, 1e-6);
    EXPECT_NEAR(roundtrip.z_m, original.z_m, 1e-6);
}

TEST(Roundtrip, LocalFrameOriginIsZero)
{
    const Geodetic origin{.latitude_deg = 60.0, .longitude_deg = 100.0, .altitude_m = 10.0};
    const ENUFrame enuFrame{.origin = origin};
    const NEDFrame nedFrame{.origin = origin};

    const auto point = Coordinate::FromGeodetic(origin, ECEFFrame{});

    const ENU enu = point.toENU(enuFrame).value;
    const NED ned = point.toNED(nedFrame).value;

    EXPECT_NEAR(enu.east_m, 0.0, 1e-6);
    EXPECT_NEAR(enu.north_m, 0.0, 1e-6);
    EXPECT_NEAR(enu.up_m, 0.0, 1e-6);

    EXPECT_NEAR(ned.north_m, 0.0, 1e-6);
    EXPECT_NEAR(ned.east_m, 0.0, 1e-6);
    EXPECT_NEAR(ned.down_m, 0.0, 1e-6);
}

TEST(Roundtrip, RandomizedGeodeticEcefGeodetic)
{
    for (int i = 1; i < 100; ++i)
    {
        const double lat = -89.0 + static_cast<double>((i * 41) % 179);
        const double lon = -179.0 + static_cast<double>((i * 59) % 358);
        const double alt = -400.0 + static_cast<double>((i * 97) % 900'000);

        const Geodetic original{
            .latitude_deg = lat,
            .longitude_deg = lon,
            .altitude_m = alt,
        };

        const auto point = Coordinate::FromGeodetic(original, ECEFFrame{});
        const Geodetic roundtrip = point.toGeodetic();

        EXPECT_NEAR(roundtrip.latitude_deg, lat, 1e-8) << "i=" << i;
        EXPECT_NEAR(roundtrip.longitude_deg, lon, 1e-8) << "i=" << i;
        EXPECT_NEAR(roundtrip.altitude_m, alt, 1e-3) << "i=" << i;
    }
}
