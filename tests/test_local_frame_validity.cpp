#include <gtest/gtest.h>

#include <geoframe/geoframe.hpp>

using namespace geoframe;

namespace
{
ENUFrame makeENUFrame(double warningRadiusM, double criticalRadiusM)
{
    return ENUFrame{
        .origin = Geodetic{
            .latitude_deg = 30.0,
            .longitude_deg = 10.0,
            .altitude_m = 0.0,
        },
        .validity_policy = LocalFrameValidityPolicy{
            .warning_radius_m = warningRadiusM,
            .critical_radius_m = criticalRadiusM,
        },
    };
}

NEDFrame makeNEDFrame(double warningRadiusM, double criticalRadiusM)
{
    return NEDFrame{
        .origin = Geodetic{
            .latitude_deg = 30.0,
            .longitude_deg = 10.0,
            .altitude_m = 0.0,
        },
        .validity_policy = LocalFrameValidityPolicy{
            .warning_radius_m = warningRadiusM,
            .critical_radius_m = criticalRadiusM,
        },
    };
}
} // namespace

TEST(LocalFrameValidity, OriginIsValid)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    const auto point = Coordinate::FromGeodetic(frame.origin, ECEFFrame{});

    const auto result = point.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Valid);
    EXPECT_NEAR(result.assessment.metrics.horizontal_distance_m, 0.0, 1e-6);
}

TEST(LocalFrameValidity, BelowWarningRadius)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    Geodetic target = frame.origin;
    target.latitude_deg += 0.001; // roughly ~111 m

    const auto point = Coordinate::FromGeodetic(target, ECEFFrame{});
    const auto result = point.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Valid);
}

TEST(LocalFrameValidity, ExactlyAtWarningRadius)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    const ENU exactlyAtWarning{.east_m = 1000.0, .north_m = 0.0, .up_m = 0.0};

    const auto point = Coordinate::FromENU(exactlyAtWarning, frame);
    const auto result = point.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Warning);
}

TEST(LocalFrameValidity, AboveWarningRadius)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    const ENU point{.east_m = 1500.0, .north_m = 0.0, .up_m = 0.0};

    const auto coordinate = Coordinate::FromENU(point, frame);
    const auto result = coordinate.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Warning);
}

TEST(LocalFrameValidity, ExactlyAtCriticalRadius)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    const ENU point{.east_m = 5000.0, .north_m = 0.0, .up_m = 0.0};

    const auto coordinate = Coordinate::FromENU(point, frame);
    const auto result = coordinate.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Critical);
}

TEST(LocalFrameValidity, AboveCriticalRadius)
{
    const ENUFrame frame = makeENUFrame(1000.0, 5000.0);
    const ENU point{.east_m = 10000.0, .north_m = 0.0, .up_m = 0.0};

    const auto coordinate = Coordinate::FromENU(point, frame);
    const auto result = coordinate.toENU(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Critical);
}

TEST(LocalFrameValidity, NEDIndependentClassification)
{
    const NEDFrame frame = makeNEDFrame(1000.0, 5000.0);
    const NED point{.north_m = 0.0, .east_m = 6000.0, .down_m = 0.0};

    const auto coordinate = Coordinate::FromNED(point, frame);
    const auto result = coordinate.toNED(frame);

    EXPECT_EQ(result.assessment.validity, LocalFrameValidity::Critical);
}

TEST(LocalFrameValidity, EquivalentENUAndNEDProduceEquivalentMetrics)
{
    const ENUFrame enuFrame = makeENUFrame(1000.0, 5000.0);
    const NEDFrame nedFrame = makeNEDFrame(1000.0, 5000.0);

    const ENU enuPoint{.east_m = 300.0, .north_m = 400.0, .up_m = -50.0};
    const NED nedPoint{
        .north_m = enuPoint.north_m,
        .east_m = enuPoint.east_m,
        .down_m = -enuPoint.up_m,
    };

    const auto enuResult = Coordinate::FromENU(enuPoint, enuFrame).toENU(enuFrame);
    const auto nedResult = Coordinate::FromNED(nedPoint, nedFrame).toNED(nedFrame);

    EXPECT_NEAR(
        enuResult.assessment.metrics.horizontal_distance_m,
        nedResult.assessment.metrics.horizontal_distance_m,
        1e-9
    );
    EXPECT_NEAR(
        enuResult.assessment.metrics.spatial_distance_m,
        nedResult.assessment.metrics.spatial_distance_m,
        1e-9
    );
    EXPECT_NEAR(
        enuResult.assessment.metrics.estimated_curvature_deviation_m,
        nedResult.assessment.metrics.estimated_curvature_deviation_m,
        1e-9
    );
    EXPECT_EQ(enuResult.assessment.validity, nedResult.assessment.validity);
}

TEST(LocalFrameValidity, CurvatureDeviationVariesWithLatitude)
{
    const ENUFrame equatorFrame{
        .origin = Geodetic{.latitude_deg = 0.0, .longitude_deg = 0.0, .altitude_m = 0.0},
    };
    const ENUFrame polarFrame{
        .origin = Geodetic{.latitude_deg = 89.0, .longitude_deg = 0.0, .altitude_m = 0.0},
    };

    const ENU point{.east_m = 50000.0, .north_m = 0.0, .up_m = 0.0};

    const auto equatorResult =
        Coordinate::FromENU(point, equatorFrame).toENU(equatorFrame);
    const auto polarResult = Coordinate::FromENU(point, polarFrame).toENU(polarFrame);

    EXPECT_GT(equatorResult.assessment.metrics.estimated_curvature_deviation_m, 0.0);
    EXPECT_GT(polarResult.assessment.metrics.estimated_curvature_deviation_m, 0.0);
    EXPECT_NE(
        equatorResult.assessment.metrics.estimated_curvature_deviation_m,
        polarResult.assessment.metrics.estimated_curvature_deviation_m
    );
}
