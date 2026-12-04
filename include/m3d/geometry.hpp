#pragma once
#include <cassert>
#include "vec3.hpp"

namespace m3d
{
    /// @brief Rayo: los puntos o + t·d con t >= 0.
    ///
    /// Las funciones de intersect.hpp esperan `d` unitario, para que `t` sea una
    /// distancia en unidades del mundo.
    struct Ray
    {
        Vec3 o{};
        Vec3 d{};

        constexpr Ray() = default;
        constexpr Ray(Vec3 origin, Vec3 D) : o(origin), d(D) {}
    };

    /// @brief Segmento de `a` a `b`: los puntos a + t·d con t en [0, 1] y d = b - a.
    ///
    /// `d` se calcula en el constructor. Si se cambia `a` o `b` a mano, `d` no se actualiza.
    struct Segment
    {
        Vec3 a{};
        Vec3 b{};
        Vec3 d{};

        constexpr Segment() = default;
        constexpr Segment(const Vec3 &p1, const Vec3 &p2) : a(p1), b(p2), d(p2 - p1) {}
    };

    /// @brief Punto del segmento más cercano a `point`.
    ///
    /// Proyecta `point` sobre la recta y satura `t` a [0, 1], así que el resultado
    /// puede ser un extremo.
    /// @param[out] t Parámetro del punto devuelto, en [0, 1]. Con un segmento
    ///               degenerado (a == b), 0.
    /// @return El punto a + t·d.
    constexpr Vec3 closest_point_on_segment(const Vec3 &point, const Segment &segment, f32 &t)
    {
        const f32 dot_d = dot(segment.d, segment.d);
        if (dot_d == 0.0f)
        {
            t = 0.0f;
            return segment.a;
        }

        t = dot(point - segment.a, segment.d) / dot_d;

        if (t < 0.0f)
        {
            t = 0.0f;
            return segment.a;
        }
        else if (t > 1.0f)
        {
            t = 1.0f;
            return segment.b;
        }

        return segment.a + t * segment.d;
    }

    /// @brief Caja alineada con los ejes (axis-aligned bounding box), dada por sus
    /// esquinas mínima y máxima.
    ///
    /// Las funciones que la reciben comprueban con assert que min <= max en cada eje.
    struct AABB
    {
        Vec3 min{};
        Vec3 max{};

        constexpr AABB() = default;
        constexpr AABB(Vec3 minimum, Vec3 maximum) : min(minimum), max(maximum) {}
    };

    /// @brief true si `point` está dentro de la caja o en su borde.
    /// @pre box.min <= box.max en cada eje (assert en Debug).
    constexpr bool aabb_contains_point(const AABB &box, const Vec3 &point)
    {
        assert(box.min.x <= box.max.x && box.min.y <= box.max.y && box.min.z <= box.max.z);

        for (int i{0}; i < 3; i++)
        {
            if (point[i] < box.min[i] || point[i] > box.max[i])
            {
                return false;
            }
        }

        return true;
    }

    /// @brief true si las dos cajas se solapan. Tocarse por una cara cuenta como solapar.
    ///
    /// Dos AABB no se solapan si y solo si están separadas en algún eje.
    /// @pre min <= max en cada eje de las dos cajas (assert en Debug).
    constexpr bool aabb_overlap(const AABB &a, const AABB &b)
    {
        assert(a.min.x <= a.max.x && a.min.y <= a.max.y && a.min.z <= a.max.z);
        assert(b.min.x <= b.max.x && b.min.y <= b.max.y && b.min.z <= b.max.z);

        for (int i{0}; i < 3; i++)
        {
            if (a.max[i] < b.min[i] || b.max[i] < a.min[i])
            {
                return false;
            }
        }

        return true;
    }

    /// @brief Esfera de centro `c` y radio `r`. Las funciones esperan r >= 0.
    struct Sphere
    {
        Vec3 c{};
        f32 r{};

        constexpr Sphere() = default;
        constexpr Sphere(Vec3 center, f32 radius) : c(center), r(radius) {}
    };

    /// @brief Plano: los puntos p que cumplen dot(n, p) = k.
    ///
    /// Con `n` unitaria, como esperan las funciones de intersect.hpp, el punto del
    /// plano más cercano al origen es k·n.
    struct Plane
    {
        Vec3 n{}; // normal
        f32 k{};  // dot(n,q), q es un punto del plano

        constexpr Plane() = default;
        /// @brief Plano de normal `normal` que pasa por `point`.
        constexpr Plane(Vec3 normal, Vec3 point) : n(normal), k(dot(normal, point)) {}
        /// @brief Plano a partir de la normal y de `k`.
        constexpr Plane(Vec3 normal, f32 k_parameter) : n(normal), k(k_parameter) {}
    };
}
