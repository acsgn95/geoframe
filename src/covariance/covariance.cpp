#include <geoframe/covariance.hpp>

#include <cmath>
#include <stdexcept>
#include <string>

namespace geoframe
{

namespace
{

void validateFinite(double value, const char* name)
{
    if (!std::isfinite(value))
    {
        throw std::invalid_argument(
            std::string("geoframe: non-finite covariance value for ") + name
        );
    }
}

} // namespace

Covariance3::Covariance3(
    double xx,
    double xy,
    double xz,
    double yy,
    double yz,
    double zz
)
    : xx_(xx)
    , xy_(xy)
    , xz_(xz)
    , yy_(yy)
    , yz_(yz)
    , zz_(zz)
{
    validateFinite(xx, "xx");
    validateFinite(xy, "xy");
    validateFinite(xz, "xz");
    validateFinite(yy, "yy");
    validateFinite(yz, "yz");
    validateFinite(zz, "zz");
}

double Covariance3::at(std::size_t row, std::size_t column) const
{
    if (row > 2 || column > 2)
    {
        throw std::invalid_argument(
            "geoframe: Covariance3::at row/column must be in [0, 2]"
        );
    }

    static constexpr std::size_t kIndex[3][3] = {
        {0, 1, 2},
        {1, 3, 4},
        {2, 4, 5},
    };
    const double values[6] = {xx_, xy_, xz_, yy_, yz_, zz_};
    return values[kIndex[row][column]];
}

double Covariance3::trace() const noexcept
{
    return xx_ + yy_ + zz_;
}

double Covariance3::determinant() const noexcept
{
    return xx_ * (yy_ * zz_ - yz_ * yz_) - xy_ * (xy_ * zz_ - yz_ * xz_)
        + xz_ * (xy_ * yz_ - yy_ * xz_);
}

bool Covariance3::isPositiveSemiDefinite(double tolerance) const noexcept
{
    const double m1 = xx_;
    const double m2 = xx_ * yy_ - xy_ * xy_;
    const double m3 = determinant();

    return m1 >= -tolerance && m2 >= -tolerance && m3 >= -tolerance;
}

} // namespace geoframe
