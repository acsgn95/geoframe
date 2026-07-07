#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include <geoframe/covariance.hpp>

using namespace geoframe;

TEST(Covariance, ConstructionAndAccess)
{
    const Covariance3 p(1.0, 0.1, 0.2, 2.0, 0.3, 3.0);

    EXPECT_DOUBLE_EQ(p.xx(), 1.0);
    EXPECT_DOUBLE_EQ(p.xy(), 0.1);
    EXPECT_DOUBLE_EQ(p.xz(), 0.2);
    EXPECT_DOUBLE_EQ(p.yy(), 2.0);
    EXPECT_DOUBLE_EQ(p.yz(), 0.3);
    EXPECT_DOUBLE_EQ(p.zz(), 3.0);
}

TEST(Covariance, SymmetricAccess)
{
    const Covariance3 p(1.0, 0.1, 0.2, 2.0, 0.3, 3.0);

    EXPECT_DOUBLE_EQ(p.at(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(p.at(0, 1), 0.1);
    EXPECT_DOUBLE_EQ(p.at(1, 0), 0.1);
    EXPECT_DOUBLE_EQ(p.at(0, 2), 0.2);
    EXPECT_DOUBLE_EQ(p.at(2, 0), 0.2);
    EXPECT_DOUBLE_EQ(p.at(1, 1), 2.0);
    EXPECT_DOUBLE_EQ(p.at(1, 2), 0.3);
    EXPECT_DOUBLE_EQ(p.at(2, 1), 0.3);
    EXPECT_DOUBLE_EQ(p.at(2, 2), 3.0);
}

TEST(Covariance, AtRejectsOutOfRange)
{
    const Covariance3 p(1.0, 0.0, 0.0, 1.0, 0.0, 1.0);
    EXPECT_THROW((void)p.at(3, 0), std::invalid_argument);
    EXPECT_THROW((void)p.at(0, 3), std::invalid_argument);
}

TEST(Covariance, RejectsNonFiniteValues)
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW(Covariance3(nan, 0.0, 0.0, 1.0, 0.0, 1.0), std::invalid_argument);

    const double inf = std::numeric_limits<double>::infinity();
    EXPECT_THROW(Covariance3(1.0, 0.0, 0.0, inf, 0.0, 1.0), std::invalid_argument);
}

TEST(Covariance, TraceIsSumOfDiagonal)
{
    const Covariance3 p(1.0, 0.0, 0.0, 2.0, 0.0, 3.0);
    EXPECT_DOUBLE_EQ(p.trace(), 6.0);
}

TEST(Covariance, IsotropicIsPositiveSemiDefinite)
{
    const Covariance3 p(4.0, 0.0, 0.0, 4.0, 0.0, 4.0);
    EXPECT_TRUE(p.isPositiveSemiDefinite());
    EXPECT_DOUBLE_EQ(p.determinant(), 64.0);
}

TEST(Covariance, DetectsNonPositiveSemiDefinite)
{
    // Off-diagonal too large relative to diagonal -> not PSD.
    const Covariance3 p(1.0, 10.0, 0.0, 1.0, 0.0, 1.0);
    EXPECT_FALSE(p.isPositiveSemiDefinite());
}

TEST(Covariance, ZeroMatrixIsPositiveSemiDefinite)
{
    const Covariance3 p(0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    EXPECT_TRUE(p.isPositiveSemiDefinite());
}

TEST(Covariance, RandomizedPositiveSemiDefiniteMatrices)
{
    // P = A * A^T is guaranteed PSD for any A. Deterministic pseudo-random
    // generation (no external RNG dependency, no flakiness).
    for (int seed = 1; seed <= 20; ++seed)
    {
        double a[3][3];
        int counter = seed;
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                counter = (counter * 1103515245 + 12345) & 0x7fffffff;
                a[i][j] = -5.0 + 10.0 * (static_cast<double>(counter % 1000) / 1000.0);
            }
        }

        double p[3][3] = {};
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                double sum = 0.0;
                for (int k = 0; k < 3; ++k)
                {
                    sum += a[i][k] * a[j][k];
                }
                p[i][j] = sum;
            }
        }

        const Covariance3 covariance(
            p[0][0], p[0][1], p[0][2], p[1][1], p[1][2], p[2][2]
        );

        EXPECT_TRUE(covariance.isPositiveSemiDefinite(1e-6)) << "seed=" << seed;
    }
}
