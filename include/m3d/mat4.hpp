#pragma once
#include "core.hpp"
#include "mat3.hpp"
#include "vec4.hpp"
#include <cassert>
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

    constexpr f32 determinant(const Mat4 &m)
    {
        return m.cols[0].x * determinant(Mat3{remove_component(m.cols[1], 0), remove_component(m.cols[2], 0), remove_component(m.cols[3], 0)}) -
               m.cols[0].y * determinant(Mat3{remove_component(m.cols[1], 1), remove_component(m.cols[2], 1), remove_component(m.cols[3], 1)}) +
               m.cols[0].z * determinant(Mat3{remove_component(m.cols[1], 2), remove_component(m.cols[2], 2), remove_component(m.cols[3], 2)}) -
               m.cols[0].w * determinant(Mat3{remove_component(m.cols[1], 3), remove_component(m.cols[2], 3), remove_component(m.cols[3], 3)});
    }

    constexpr Mat4 transpose(const Mat4 &m)
    {
        return {{m.cols[0].x, m.cols[1].x, m.cols[2].x, m.cols[3].x},
                {m.cols[0].y, m.cols[1].y, m.cols[2].y, m.cols[3].y},
                {m.cols[0].z, m.cols[1].z, m.cols[2].z, m.cols[3].z},
                {m.cols[0].w, m.cols[1].w, m.cols[2].w, m.cols[3].w}};
    }

    constexpr Vec4 cross(const Vec4 &vec1, const Vec4 &vec2, const Vec4 &vec3)
    {
        return {
            determinant(Mat3{remove_component(vec1, 0), remove_component(vec2, 0), remove_component(vec3, 0)}),
            -determinant(Mat3{remove_component(vec1, 1), remove_component(vec2, 1), remove_component(vec3, 1)}),
            determinant(Mat3{remove_component(vec1, 2), remove_component(vec2, 2), remove_component(vec3, 2)}),
            -determinant(Mat3{remove_component(vec1, 3), remove_component(vec2, 3), remove_component(vec3, 3)})};
    }

    constexpr Mat4 inverse(const Mat4 &m)
    {
        const f32 det = determinant(m);
        assert(!nearly_equal(det, 0.0f, 1e-5f, 1e-12f));
        const f32 det_1 = 1.0f / det;

        return transpose(Mat4{
            cross(m.cols[1], m.cols[2], m.cols[3]) * det_1,
            -cross(m.cols[0], m.cols[2], m.cols[3]) * det_1,
            cross(m.cols[0], m.cols[1], m.cols[3]) * det_1,
            -cross(m.cols[0], m.cols[1], m.cols[2]) * det_1});
    }

    inline Mat4 look_at(const Vec3 &eye, const Vec3 &center, const Vec3 &up)
    {
        const Vec3 f = normalize(center - eye);
        const Vec3 r = normalize(cross(f, up));
        const Vec3 u = cross(r, f);

        const Mat4 R = {{r, 0}, {u, 0}, {-f, 0}, {0, 0, 0, 1}};

        return transpose(R) * translate(-eye);
    }

    // fov_y se espra en radianes
    inline Mat4 perspective(const f32 fov_y, const f32 aspect, const f32 z_near, const f32 z_far)
    {
        assert(fov_y > 0.0f && fov_y < kPi);
        assert(z_near > 0.0f);
        assert(z_near < z_far);
        assert(aspect > 0.0f);

        const f32 s = 1.0f / std::tan(fov_y / 2.0f);
        const f32 A = z_far / (z_near - z_far);
        const f32 B = z_far * z_near / (z_near - z_far);

        return {{s / aspect, 0, 0, 0},
                {0, s, 0, 0},
                {0, 0, A, -1},
                {0, 0, B, 0}};
    }

    constexpr Mat4 orthographic(const f32 left, const f32 right, const f32 bottom, const f32 top, const f32 z_near, const f32 z_far)
    {
        assert(!nearly_equal(right - left, 0.0f));
        assert(!nearly_equal(top - bottom, 0.0f));
        assert(z_near < z_far);

        const f32 C = 1.0f / (z_near - z_far);
        const f32 D = z_near / (z_near - z_far);
        const f32 E = 2.0f / (right - left);
        const f32 F = -(right + left) / (right - left);
        const f32 G = 2.0f / (top - bottom);
        const f32 H = -(top + bottom) / (top - bottom);

        return {{E, 0, 0, 0}, {0, G, 0, 0}, {0, 0, C, 0}, {F, H, D, 1.0f}};
    }

    constexpr bool nearly_equal(const Mat4 &m1, const Mat4 &m2, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(m1.cols[0], m2.cols[0], epsilon, abs_eps) &&
               nearly_equal(m1.cols[1], m2.cols[1], epsilon, abs_eps) &&
               nearly_equal(m1.cols[2], m2.cols[2], epsilon, abs_eps) &&
               nearly_equal(m1.cols[3], m2.cols[3], epsilon, abs_eps);
    }
}
