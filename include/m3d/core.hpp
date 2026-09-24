#pragma once
#include <cmath>
#include <algorithm>

namespace m3d
{
    using f32 = float;

    inline constexpr f32 kPi = 3.14159265358979323846f;
    inline constexpr f32 kTwoPi = 2.0f * kPi;
    inline constexpr f32 kDegToRad = kPi / 180.0f;
    inline constexpr f32 kRadToDeg = 180.0f / kPi;

    constexpr f32 radians(f32 deg) { return deg * kDegToRad; }
    constexpr f32 degrees(f32 rad) { return rad * kRadToDeg; }

    constexpr bool nearly_equal(f32 x, f32 y, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        f32 diff = std::abs(x - y);
        if (diff < abs_eps)
            return true;
        return diff <= epsilon * std::max(std::abs(x), std::abs(y));
    }
}
