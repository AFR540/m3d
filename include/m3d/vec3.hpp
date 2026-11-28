#pragma once
#include "core.hpp"
#include <cassert>
#include <cmath>
#include <algorithm>

namespace m3d
{
    struct Vec3
    {
        f32 x{}, y{}, z{};

        constexpr Vec3() = default;
        constexpr Vec3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
        explicit constexpr Vec3(f32 s) : x(s), y(s), z(s) {}

        constexpr f32 &operator[](int i)
        {
            assert(i >= 0 && i < 3);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            default:
                assert(false);
                return x; // This should never happen
            }
        }
        constexpr const f32 &operator[](int i) const
        {
            assert(i >= 0 && i < 3);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            default:
                assert(false);
                return x; // This should never happen
            }
        }

        constexpr Vec3 &operator+=(const Vec3 &other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }

        constexpr Vec3 &operator-=(const Vec3 &other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }

        constexpr Vec3 &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }

        constexpr Vec3 &operator/=(f32 scalar)
        {
            assert(scalar != 0.0f); // Prevent division by zero
            // Dividing by a scalar is equivalent to multiplying by its reciprocal
            // One division and three multiplications are generally faster than three divisions.
            // It has to be tested with nearly_equal because x *=(1.0f / scalar) might not be exactly equal to x /= scalar due to floating-point precision issues.
            f32 invScalar = 1.0f / scalar;
            x *= invScalar;
            y *= invScalar;
            z *= invScalar;
            return *this;
        }

        bool operator==(const Vec3 &other) const = default;
    };

    constexpr Vec3 operator+(Vec3 a, const Vec3 &b)
    {
        return a += b;
    }

    constexpr Vec3 operator-(Vec3 a, const Vec3 &b)
    {
        return a -= b;
    }

    constexpr Vec3 operator-(Vec3 a)
    {
        return a *= -1.0f;
    }

    constexpr Vec3 operator*(Vec3 a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Vec3 operator*(const f32 &b, Vec3 a)
    {
        return a *= b;
    }

    constexpr Vec3 operator/(Vec3 a, const f32 &b)
    {
        return a /= b;
    }

    constexpr Vec3 min(const Vec3 &a, const Vec3 &b)
    {
        return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
    }

    constexpr Vec3 max(const Vec3 &a, const Vec3 &b)
    {
        return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
    }

    constexpr bool nearly_equal(const Vec3 &a, const Vec3 &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps);
    }

    constexpr f32 dot(const Vec3 &v1, const Vec3 &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }

    constexpr f32 length_squared(const Vec3 &v)
    {
        return power(v.x, 2) + power(v.y, 2) + power(v.z, 2);
    }

    inline f32 length(const Vec3 &v)
    {
        return std::sqrt(length_squared(v));
    }

    inline Vec3 normalize(const Vec3 &v)
    {
        f32 lengthSquared = length_squared(v);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Vec3{v.x / l, v.y / l, v.z / l};
    }

    constexpr Vec3 cross(const Vec3 &v1, const Vec3 &v2)
    {
        return {
            v1.y * v2.z - v1.z * v2.y,
            v1.z * v2.x - v1.x * v2.z,
            v1.x * v2.y - v1.y * v2.x};
    }

    constexpr Vec3 reflect(const Vec3 &v, const Vec3 &n)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        f32 d = dot(n, v);
        Vec3 normal = {2 * n.x * d, 2 * n.y * d, 2 * n.z * d};
        return {v.x - normal.x, v.y - normal.y, v.z - normal.z};
    }

    inline f32 distance(const Vec3 &a, const Vec3 &b)
    {
        Vec3 ab = {b.x - a.x, b.y - a.y, b.z - a.z};
        return length(ab);
    }
}
