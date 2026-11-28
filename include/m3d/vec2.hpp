#pragma once
#include "core.hpp"
#include <cassert>
#include <cmath>
#include <algorithm>

namespace m3d
{
    struct Vec2
    {
        f32 x{}, y{};

        constexpr Vec2() = default;
        constexpr Vec2(f32 a, f32 b) : x(a), y(b) {}
        explicit constexpr Vec2(f32 s) : x(s), y(s) {}

        constexpr f32 &operator[](int i)
        {
            assert(i >= 0 && i < 2);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            default:
                assert(false);
                return x; // This should never happen
            }
        }
        constexpr const f32 &operator[](int i) const
        {
            assert(i >= 0 && i < 2);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            default:
                assert(false);
                return x; // This should never happen
            }
        }

        constexpr Vec2 &operator+=(const Vec2 &other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }

        constexpr Vec2 &operator-=(const Vec2 &other)
        {
            x -= other.x;
            y -= other.y;
            return *this;
        }

        constexpr Vec2 &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        constexpr Vec2 &operator/=(f32 scalar)
        {
            assert(scalar != 0.0f); // Prevent division by zero
            // Dividing by a scalar is equivalent to multiplying by its reciprocal
            // One division and two multiplications are generally faster than two divisions.
            // It has to be tested with nearly_equal because x *=(1.0f / scalar) might not be exactly equal to x /= scalar due to floating-point precision issues.
            f32 invScalar = 1.0f / scalar;
            x *= invScalar;
            y *= invScalar;
            return *this;
        }

        bool operator==(const Vec2 &other) const = default;
    };

    constexpr Vec2 operator+(Vec2 a, const Vec2 &b)
    {
        return a += b;
    }

    constexpr Vec2 operator-(Vec2 a, const Vec2 &b)
    {
        return a -= b;
    }

    constexpr Vec2 operator-(Vec2 a)
    {
        return a *= -1.0f;
    }

    constexpr Vec2 operator*(Vec2 a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Vec2 operator*(const f32 &b, Vec2 a)
    {
        return a *= b;
    }

    constexpr Vec2 operator/(Vec2 a, const f32 &b)
    {
        return a /= b;
    }

    constexpr Vec2 min(const Vec2 &a, const Vec2 &b)
    {
        return {std::min(a.x, b.x), std::min(a.y, b.y)};
    }

    constexpr Vec2 max(const Vec2 &a, const Vec2 &b)
    {
        return {std::max(a.x, b.x), std::max(a.y, b.y)};
    }

    constexpr bool nearly_equal(const Vec2 &a, const Vec2 &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps);
    }

    constexpr f32 dot(const Vec2 &v1, const Vec2 &v2)
    {
        return v1.x * v2.x + v1.y * v2.y;
    }

    constexpr f32 length_squared(const Vec2 &v)
    {
        return power(v.x, 2) + power(v.y, 2);
    }

    inline f32 length(const Vec2 &v)
    {
        return std::sqrt(length_squared(v));
    }

    inline Vec2 normalize(const Vec2 &v)
    {
        f32 lengthSquared = length_squared(v);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Vec2{v.x / l, v.y / l};
    }

    constexpr f32 perp_dot(const Vec2 &v1, const Vec2 &v2)
    {
        return (v1.x * v2.y - v1.y * v2.x);
    }

    constexpr Vec2 reflect(const Vec2 &v, const Vec2 &n)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        f32 d = dot(n, v);
        Vec2 normal = {2 * n.x * d, 2 * n.y * d};
        return {v.x - normal.x, v.y - normal.y};
    }

    inline f32 distance(const Vec2 &a, const Vec2 &b)
    {
        Vec2 ab = {b.x - a.x, b.y - a.y};
        return length(ab);
    }
}
