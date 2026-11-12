#pragma once
#include "core.hpp"
#include "vec3.hpp"
#include "mat4.hpp"
#include <cassert>
#include <cmath>

namespace m3d
{
    struct Quat
    {
        f32 x{}, y{}, z{}, w{1.0f};

        constexpr Quat() = default;
        constexpr Quat(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}

        f32 &operator[](int i)
        {
            assert(i >= 0 && i < 4);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
            default:
                assert(false);
                return x; // This should never happen
            }
        }
        const f32 &operator[](int i) const
        {
            assert(i >= 0 && i < 4);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
            default:
                assert(false);
                return x; // This should never happen
            }
        }

        constexpr Quat &operator+=(const Quat &other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return *this;
        }

        constexpr Quat &operator-=(const Quat &other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return *this;
        }

        constexpr Quat &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            w *= scalar;
            return *this;
        }

        constexpr Quat &operator/=(f32 scalar)
        {
            assert(scalar != 0.0f); // Prevent division by zero
            // Dividing by a scalar is equivalent to multiplying by its reciprocal
            // One division and four multiplications are generally faster than four divisions.
            // It has to be tested with nearly_equal because x *=(1.0f / scalar) might not be exactly equal to x /= scalar due to floating-point precision issues.
            f32 invScalar = 1.0f / scalar;
            x *= invScalar;
            y *= invScalar;
            z *= invScalar;
            w *= invScalar;
            return *this;
        }
    };

    constexpr Quat operator+(Quat a, const Quat &b)
    {
        return a += b;
    }

    constexpr Quat operator-(Quat a, const Quat &b)
    {
        return a -= b;
    }

    constexpr Quat operator-(Quat a)
    {
        return a *= -1.0f;
    }

    constexpr Quat operator*(Quat a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Quat operator*(const f32 &b, Quat a)
    {
        return a *= b;
    }

    constexpr Quat operator*(const Quat &a, const Quat &b)
    {
        const Vec3 a3 = Vec3{a.x, a.y, a.z};
        const Vec3 b3 = Vec3{b.x, b.y, b.z};
        const Vec3 crossA3B3 = cross(a3, b3);

        return Quat{a.w * b.x + a.x * b.w + crossA3B3.x,
                    a.w * b.y + a.y * b.w + crossA3B3.y,
                    a.w * b.z + a.z * b.w + crossA3B3.z,
                    a.w * b.w - dot(a3, b3)};
    }

    constexpr Quat operator/(Quat a, const f32 &b)
    {
        return a /= b;
    }

    inline Quat from_axis_angle(const Vec3 &n, f32 rad)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        const f32 s = std::sin(rad / 2.0f);
        const f32 w = std::cos(rad / 2.0f);

        return Quat{n.x * s, n.y * s, n.z * s, w};
    }

    constexpr f32 dot(const Quat &v1, const Quat &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w;
    }

    constexpr Quat conjugate(const Quat &q)
    {
        return {-q.x, -q.y, -q.z, q.w};
    }

    constexpr Quat inverse(const Quat &q)
    {
        f32 lengthSquared = dot(q, q);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        return conjugate(q) / lengthSquared;
    }

    inline Quat normalize(const Quat &q)
    {
        f32 lengthSquared = dot(q, q);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Quat{q.x / l, q.y / l, q.z / l, q.w / l};
    }

    constexpr Vec3 rotate(const Quat &q, const Vec3 &v)
    {
        assert(nearly_equal(dot(q, q), 1.0f));
        const Vec3 u{q.x, q.y, q.z};
        const Vec3 cross_uv = cross(u, v);

        return v + 2 * q.w * cross_uv + 2 * cross(u, cross_uv);
    }

    constexpr Mat4 to_mat4(const Quat &q)
    {
        // rotate assert will detect unnormalized quat in debug mode
        return {
            {rotate(q, {1, 0, 0}), 0},
            {rotate(q, {0, 1, 0}), 0},
            {rotate(q, {0, 0, 1}), 0},
            {0, 0, 0, 1}};
    }

    constexpr bool nearly_equal(const Quat &a, const Quat &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps) &&
               nearly_equal(a.w, b.w, epsilon, abs_eps);
    }
}
