#pragma once
#include "core.hpp"
#include "quat.hpp"
#include <cmath>

namespace m3d
{

    constexpr Quat lerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        return (1 - t) * q1 + t * q2;
    }

    inline Quat slerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        const f32 d = dot(q1, q2);
        const f32 shortPath = d < 0 ? -1.0f : 1.0f;
        if (d * shortPath > 1.0f - 6e-8f)
        {
            return lerp(q1, q2 * shortPath, t);
        }

        const f32 omega = std::acos(d * shortPath);
        const f32 denominator = std::sin(omega);

        return (std::sin((1.0f - t) * omega) / denominator) * q1 + (std::sin(t * omega) / denominator) * q2 * shortPath;
    }

    inline Quat nlerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        const f32 d = dot(q1, q2);
        const f32 shortPath = d < 0 ? -1.0f : 1.0f;

        return normalize(lerp(q1, q2 * shortPath, t));
    }
}
