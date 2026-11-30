#pragma once
#include "core.hpp"
#include "vec2.hpp"
#include "vec3.hpp"
#include "vec4.hpp"
#include "quat.hpp"
#include <cmath>

namespace m3d
{

    // Interpola en linea recta de q1 (t = 0) a q2 (t = 1); con cuaterniones no normaliza ni coge el camino corto
    constexpr Quat lerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        return (1 - t) * q1 + t * q2;
    }

    constexpr Vec2 lerp(const Vec2 &v1, const Vec2 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }
    constexpr Vec3 lerp(const Vec3 &v1, const Vec3 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }
    constexpr Vec4 lerp(const Vec4 &v1, const Vec4 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }

    // Interpola por el arco de la esfera unidad, a velocidad angular constante y por el camino corto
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

    // lerp por el camino corto y normalizado: misma trayectoria que slerp, mas barato, pero sin velocidad constante
    inline Quat nlerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        const f32 d = dot(q1, q2);
        const f32 shortPath = d < 0 ? -1.0f : 1.0f;

        return normalize(lerp(q1, q2 * shortPath, t));
    }
}
