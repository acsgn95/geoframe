#pragma once

namespace geoframe::detail
{

/// Internal fixed-size 3x3 matrix utility. Implementation detail only --
/// never exposed in the public API.
struct Matrix3
{
    // Row-major: m[row][col].
    double m[3][3];

    [[nodiscard]] constexpr Matrix3 transposed() const noexcept
    {
        return Matrix3{
            .m = {
                {m[0][0], m[1][0], m[2][0]},
                {m[0][1], m[1][1], m[2][1]},
                {m[0][2], m[1][2], m[2][2]},
            }
        };
    }

    [[nodiscard]] constexpr Matrix3 operator*(
        const Matrix3& other
    ) const noexcept
    {
        Matrix3 result{};
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                double sum = 0.0;
                for (int k = 0; k < 3; ++k)
                {
                    sum += m[i][k] * other.m[k][j];
                }
                result.m[i][j] = sum;
            }
        }
        return result;
    }
};

struct Vector3
{
    double x;
    double y;
    double z;

    [[nodiscard]] constexpr Vector3 operator-(
        const Vector3& other
    ) const noexcept
    {
        return Vector3{x - other.x, y - other.y, z - other.z};
    }

    [[nodiscard]] constexpr Vector3 operator+(
        const Vector3& other
    ) const noexcept
    {
        return Vector3{x + other.x, y + other.y, z + other.z};
    }
};

[[nodiscard]] constexpr Vector3 operator*(
    const Matrix3& matrix,
    const Vector3& vector
) noexcept
{
    return Vector3{
        matrix.m[0][0] * vector.x + matrix.m[0][1] * vector.y
            + matrix.m[0][2] * vector.z,
        matrix.m[1][0] * vector.x + matrix.m[1][1] * vector.y
            + matrix.m[1][2] * vector.z,
        matrix.m[2][0] * vector.x + matrix.m[2][1] * vector.y
            + matrix.m[2][2] * vector.z,
    };
}

} // namespace geoframe::detail
