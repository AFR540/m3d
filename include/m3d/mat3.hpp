#pragma once
#include "core.hpp"
#include "vec3.hpp"
#include <cassert>

namespace m3d
{
    struct Mat3
    {
        Vec3 cols[3];

        constexpr Mat3() : cols{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}} {};
        constexpr Mat3(Vec3 a, Vec3 b, Vec3 c) : cols{a, b, c} {};

        bool operator==(const Mat3 &other) const = default;
    };

    constexpr Mat3 identity_3()
    {
        return Mat3{};
    }

    constexpr Vec3 operator*(const Mat3 &m, const Vec3 &v)
    {
        return m.cols[0] * v.x + m.cols[1] * v.y + m.cols[2] * v.z;
    }

    constexpr Mat3 operator*(const Mat3 &m1, const Mat3 &m2)
    {
        return {{m1 * m2.cols[0]}, {m1 * m2.cols[1]}, {m1 * m2.cols[2]}};
    }

    constexpr f32 determinant(const Mat3 &m)
    {
        return dot(m.cols[0], cross(m.cols[1], m.cols[2]));
    }

    constexpr Mat3 transpose(const Mat3 &m)
    {
        return {{m.cols[0].x, m.cols[1].x, m.cols[2].x},
                {m.cols[0].y, m.cols[1].y, m.cols[2].y},
                {m.cols[0].z, m.cols[1].z, m.cols[2].z}};
    }

    constexpr Mat3 inverse(const Mat3 &m)
    {
        const f32 det = determinant(m);
        assert(!nearly_equal(det, 0.0f, 1e-5f, 1e-12f));
        const f32 det_1 = 1.0f / det;

        return transpose(Mat3{cross(m.cols[1], m.cols[2]) * det_1,
                              cross(m.cols[2], m.cols[0]) * det_1,
                              cross(m.cols[0], m.cols[1]) * det_1});
    }

    constexpr bool nearly_equal(const Mat3 &m1, const Mat3 &m2, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(m1.cols[0], m2.cols[0], epsilon, abs_eps) &&
               nearly_equal(m1.cols[1], m2.cols[1], epsilon, abs_eps) &&
               nearly_equal(m1.cols[2], m2.cols[2], epsilon, abs_eps);
    }
}
