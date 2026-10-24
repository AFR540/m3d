#pragma once
#include "core.hpp"
#include "vec4.hpp"
#include <cmath>

namespace m3d
{
    struct Mat4
    {
        Vec4 cols[4];

        constexpr Mat4() : cols{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}} {};
        constexpr Mat4(Vec4 a, Vec4 b, Vec4 c, Vec4 d) : cols{a, b, c, d} {};

        bool operator==(const Mat4 &other) const = default;
    };

    constexpr Mat4 identity()
    {
        return Mat4{};
    }

    constexpr Vec4 operator*(const Mat4 &m, const Vec4 &v)
    {
        return m.cols[0] * v.x + m.cols[1] * v.y + m.cols[2] * v.z + m.cols[3] * v.w;
    }

    constexpr Mat4 operator*(const Mat4 &m1, const Mat4 &m2)
    {
        return {{m1 * m2.cols[0]}, {m1 * m2.cols[1]}, {m1 * m2.cols[2]}, {m1 * m2.cols[3]}};
    }

    constexpr Mat4 translate(const Vec3 &t)
    {
        return {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {t, 1}};
    }

    constexpr Mat4 scale(const Vec3 &s)
    {
        return {{s.x, 0, 0, 0}, {0, s.y, 0, 0}, {0, 0, s.z, 0}, {0, 0, 0, 1}};
    }

    inline Mat4 rotate_x(f32 rad)
    {
        return {{1, 0, 0, 0},
                {0, std::cos(rad), std::sin(rad), 0},
                {0, -std::sin(rad), std::cos(rad), 0},
                {0, 0, 0, 1}};
    }

    inline Mat4 rotate_y(f32 rad)
    {
        return {{std::cos(rad), 0, -std::sin(rad), 0},
                {0, 1, 0, 0},
                {std::sin(rad), 0, std::cos(rad), 0},
                {0, 0, 0, 1}};
    }

    inline Mat4 rotate_z(f32 rad)
    {
        return {{std::cos(rad), std::sin(rad), 0, 0},
                {-std::sin(rad), std::cos(rad), 0, 0},
                {0, 0, 1, 0},
                {0, 0, 0, 1}};
    }

    constexpr bool nearly_equal(const Mat4 &m1, const Mat4 &m2, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(m1.cols[0], m2.cols[0], epsilon, abs_eps) &&
               nearly_equal(m1.cols[1], m2.cols[1], epsilon, abs_eps) &&
               nearly_equal(m1.cols[2], m2.cols[2], epsilon, abs_eps) &&
               nearly_equal(m1.cols[3], m2.cols[3], epsilon, abs_eps);
    }
}
