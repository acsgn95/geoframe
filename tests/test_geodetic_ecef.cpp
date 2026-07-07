#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include <geoframe/ellipsoid.hpp>

#include "transforms/geodetic_ecef.hpp"

using namespace geoframe;
using geoframe::detail::ecefToGeodetic;
using geoframe::detail::geodeticToECEF;

namespace
{
constexpr double kLinearToleranceM = 1e-6;
constexpr double kAngleToleranceDeg = 1e-9;
} // namespace

TEST(GeodeticECEF, EquatorLongitudeZero)
{
    const ECEF ecef =
        geodeticToECEF(Geodetic{.latitude_deg = 0.0, .longitude_deg = 0.0, .altitude_m = 0.0});

    EXPECT_NEAR(ecef.x_m, WGS84.semi_major_axis_m, kLinearToleranceM);
    EXPECT_NEAR(ecef.y_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.z_m, 0.0, kLinearToleranceM);
}

TEST(GeodeticECEF, EquatorLongitude90)
{
    const ECEF ecef = geodeticToECEF(
        Geodetic{.latitude_deg = 0.0, .longitude_deg = 90.0, .altitude_m = 0.0}
    );

    EXPECT_NEAR(ecef.x_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.y_m, WGS84.semi_major_axis_m, kLinearToleranceM);
    EXPECT_NEAR(ecef.z_m, 0.0, kLinearToleranceM);
}

TEST(GeodeticECEF, NorthPole)
{
    const ECEF ecef = geodeticToECEF(
        Geodetic{.latitude_deg = 90.0, .longitude_deg = 0.0, .altitude_m = 0.0}
    );

    EXPECT_NEAR(ecef.x_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.y_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.z_m, WGS84.semiMinorAxis(), kLinearToleranceM);
}

TEST(GeodeticECEF, SouthPole)
{
    const ECEF ecef = geodeticToECEF(
        Geodetic{.latitude_deg = -90.0, .longitude_deg = 0.0, .altitude_m = 0.0}
    );

    EXPECT_NEAR(ecef.x_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.y_m, 0.0, kLinearToleranceM);
    EXPECT_NEAR(ecef.z_m, -WGS84.semiMinorAxis(), kLinearToleranceM);
}

TEST(GeodeticECEF, NegativeAltitude)
{
    const ECEF ecef = geodeticToECEF(
        Geodetic{.latitude_deg = 0.0, .longitude_deg = 0.0, .altitude_m = -1000.0}
    );

    EXPECT_NEAR(ecef.x_m, WGS84.semi_major_axis_m - 1000.0, kLinearToleranceM);
}

TEST(GeodeticECEF, HighAltitude)
{
    const ECEF ecef = geodeticToECEF(
        Geodetic{.latitude_deg = 0.0, .longitude_deg = 0.0, .altitude_m = 1'000'000.0}
    );

    EXPECT_NEAR(
        ecef.x_m,
        WGS84.semi_major_axis_m + 1'000'000.0,
        kLinearToleranceM
    );
}

TEST(GeodeticECEF, IstanbulRoundtrip)
{
    const Geodetic original{
        .latitude_deg = 41.0082,
        .longitude_deg = 28.9784,
        .altitude_m = 120.0,
    };

    const ECEF ecef = geodeticToECEF(original);
    const Geodetic roundtrip = ecefToGeodetic(ecef);

    EXPECT_NEAR(roundtrip.latitude_deg, original.latitude_deg, kAngleToleranceDeg);
    EXPECT_NEAR(roundtrip.longitude_deg, original.longitude_deg, kAngleToleranceDeg);
    EXPECT_NEAR(roundtrip.altitude_m, original.altitude_m, kLinearToleranceM);
}

TEST(GeodeticECEF, EcefToGeodeticNorthPole)
{
    const Geodetic geodetic =
        ecefToGeodetic(ECEF{.x_m = 0.0, .y_m = 0.0, .z_m = WGS84.semiMinorAxis()});

    EXPECT_NEAR(geodetic.latitude_deg, 90.0, kAngleToleranceDeg);
    EXPECT_NEAR(geodetic.altitude_m, 0.0, kLinearToleranceM);
}

TEST(GeodeticECEF, EcefToGeodeticSouthPole)
{
    const Geodetic geodetic =
        ecefToGeodetic(ECEF{.x_m = 0.0, .y_m = 0.0, .z_m = -WGS84.semiMinorAxis()});

    EXPECT_NEAR(geodetic.latitude_deg, -90.0, kAngleToleranceDeg);
    EXPECT_NEAR(geodetic.altitude_m, 0.0, kLinearToleranceM);
}

TEST(GeodeticECEF, RejectsNonFiniteLatitude)
{
    EXPECT_THROW(
        (void)geodeticToECEF(Geodetic{
            .latitude_deg = std::numeric_limits<double>::quiet_NaN(),
            .longitude_deg = 0.0,
            .altitude_m = 0.0,
        }),
        std::invalid_argument
    );
}

TEST(GeodeticECEF, RejectsLatitudeOutOfRange)
{
    EXPECT_THROW(
        (void)geodeticToECEF(Geodetic{
            .latitude_deg = 91.0,
            .longitude_deg = 0.0,
            .altitude_m = 0.0,
        }),
        std::invalid_argument
    );

    EXPECT_THROW(
        (void)geodeticToECEF(Geodetic{
            .latitude_deg = -91.0,
            .longitude_deg = 0.0,
            .altitude_m = 0.0,
        }),
        std::invalid_argument
    );
}

TEST(GeodeticECEF, RejectsNonFiniteECEF)
{
    EXPECT_THROW(
        (void)ecefToGeodetic(ECEF{
            .x_m = std::numeric_limits<double>::infinity(),
            .y_m = 0.0,
            .z_m = 0.0,
        }),
        std::invalid_argument
    );
}

TEST(GeodeticECEF, RandomizedRoundtrip)
{
    // Deterministic pseudo-random coverage across latitude/longitude/altitude.
    for (int i = 0; i < 200; ++i)
    {
        // Avoid the exact poles (+/-90) and the +/-180 longitude seam,
        // where longitude becomes degenerate / roundtrip wraps.
        const double lat = -89.0 + static_cast<double>((i * 37) % 179);
        const double lon = -179.0 + static_cast<double>((i * 53) % 358);
        const double alt = -500.0 + 1'000'500.0 * (static_cast<double>((i * 71) % 1001)) / 1000.0;

        const Geodetic original{
            .latitude_deg = lat,
            .longitude_deg = lon,
            .altitude_m = alt,
        };

        const ECEF ecef = geodeticToECEF(original);
        const Geodetic roundtrip = ecefToGeodetic(ecef);

        EXPECT_NEAR(roundtrip.latitude_deg, lat, 1e-8) << "i=" << i;
        EXPECT_NEAR(roundtrip.longitude_deg, lon, 1e-8) << "i=" << i;
        EXPECT_NEAR(roundtrip.altitude_m, alt, 1e-4) << "i=" << i;
    }
}
