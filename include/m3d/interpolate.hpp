#pragma once
#include "core.hpp"
#include "vec2.hpp"
#include "vec3.hpp"
#include "vec4.hpp"
#include "quat.hpp"
#include <cmath>

namespace m3d
{

    /// @brief Interpola en línea recta de q1 (t = 0) a q2 (t = 1).
    ///
    /// Con quaternions no normaliza ni coge el camino corto: el resultado no es una
    /// rotación válida salvo en los extremos. Para rotaciones, usar slerp o nlerp.
    constexpr Quat lerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        return (1 - t) * q1 + t * q2;
    }

    /// @brief Interpolación lineal de v1 (t = 0) a v2 (t = 1).
    ///
    /// `t` no se satura: fuera de [0, 1] extrapola.
    constexpr Vec2 lerp(const Vec2 &v1, const Vec2 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }
    /// @brief Interpolación lineal de v1 (t = 0) a v2 (t = 1).
    ///
    /// `t` no se satura: fuera de [0, 1] extrapola.
    constexpr Vec3 lerp(const Vec3 &v1, const Vec3 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }
    /// @brief Interpolación lineal de v1 (t = 0) a v2 (t = 1).
    ///
    /// `t` no se satura: fuera de [0, 1] extrapola.
    constexpr Vec4 lerp(const Vec4 &v1, const Vec4 &v2, const f32 t)
    {
        return (1 - t) * v1 + t * v2;
    }

    /// @brief Interpola rotaciones por el arco de la esfera unidad, a velocidad angular
    /// constante y por el camino corto.
    ///
    /// Si dot(q1, q2) < 0 usa -q2, que es la misma rotación, y por eso con t = 1 puede
    /// devolver -q2 en lugar de q2. Si q1 y q2 son casi iguales hace lerp, para no
    /// dividir por sin(0). Se esperan q1 y q2 unitarios; no se comprueba.
    /// @param t Fracción del recorrido. No se satura, como en GLM.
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

    /// @brief lerp por el camino corto y normalizado.
    ///
    /// Misma trayectoria que slerp y más barato, pero sin velocidad angular constante.
    inline Quat nlerp(const Quat &q1, const Quat &q2, const f32 t)
    {
        const f32 d = dot(q1, q2);
        const f32 shortPath = d < 0 ? -1.0f : 1.0f;

        return normalize(lerp(q1, q2 * shortPath, t));
    }
}
