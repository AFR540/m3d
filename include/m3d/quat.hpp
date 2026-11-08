#pragma once
#include "core.hpp"
#include "vec3.hpp"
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
    };

    constexpr Quat operator*(Quat a, Quat b)
    {
        const Vec3 a3 = Vec3{a.x, a.y, a.z};
        const Vec3 b3 = Vec3{b.x, b.y, b.z};
        const Vec3 crossA3B3 = cross(a3, b3);

        return Quat{a.w * b.x + a.x * b.w + crossA3B3.x,
                    a.w * b.y + a.y * b.w + crossA3B3.y,
                    a.w * b.z + a.z * b.w + crossA3B3.z,
                    a.w * b.w - dot(a3, b3)};
    }

    inline Quat from_axis_angle(const Vec3 &n, f32 rad)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        const f32 s = std::sin(rad / 2.0f);
        const f32 w = std::cos(rad / 2.0f);

        return Quat{n.x * s, n.y * s, n.z * s, w};
    }

    constexpr bool nearly_equal(const Quat &a, const Quat &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps) &&
               nearly_equal(a.w, b.w, epsilon, abs_eps);
    }
}
