#pragma once
#include "geometry.hpp"
#include "core.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>

namespace m3d
{

    /// @brief Intersección de un rayo con AABB en el espacio 3D
    ///
    /// @param r Rayo con origen y dirección
    /// @param b AABB en el espacio 3D
    /// @param t_enter en que momento el rayo entra en el AABB, en unidades del mundo. Si el rayo empieza dentro del AABB, t_enter negativo. Valor por referencia
    /// @param t_exit  en que momento el rayo sale del AABB, en unidades del mundo. Valor por referencia
    /// @return verdadero si intersectan (un rayo que roza, es decir, tangente, cuenta como intersectar) falso si no. Si AABB está detrás del origen del rayo, devuelve false. Si false, t_enter y t_exit son inválidos.
    /// @pre longitud de la dirección del rayo al cuadrado = 1, es decir, dirección del rayo normalizada
    constexpr bool intersect_ray_aabb(const Ray &r, const AABB &b, f32 &t_enter, f32 &t_exit)
    {
        // Precondicion: d normalizada, para que t sea distancia en unidades del mundo.
        assert(nearly_equal(length_squared(r.d), 1.0f));

        // Intervalo acumulado: antes de mirar ningun eje, el rayo "esta
        // dentro" en todo t. Cada eje solo puede estrecharlo.
        t_enter = -std::numeric_limits<f32>::infinity();
        t_exit = std::numeric_limits<f32>::infinity();

        for (int i{0}; i < 3; i++)
        {
            // Rayo paralelo a este slab: no se divide (asi no nace el NaN).
            // Fuera del slab -> nunca entra. Dentro -> este eje no limita,
            // y no tocar t_enter / t_exit es lo mismo que darle (-inf, +inf).
            if (r.d[i] == 0.0f)
            {
                if (r.o[i] > b.max[i] || r.o[i] < b.min[i])
                {
                    return false;
                }
                continue;
            }

            const f32 t1{(b.min[i] - r.o[i]) / r.d[i]};
            const f32 t2{(b.max[i] - r.o[i]) / r.d[i]};

            // La entrada mas tardia y la salida mas temprana hasta ahora.
            t_enter = std::max(t_enter, std::min(t1, t2));
            t_exit = std::min(t_exit, std::max(t1, t2));
        }

        return t_enter <= t_exit && t_exit >= 0;
    }

    /// @brief Intersección de un rayo con una esfera en el espacio 3D
    ///
    /// @param r Rayo con origen y dirección
    /// @param s Esfera en el espacio 3D
    /// @param t_enter en que momento el rayo entra en la esfera, en unidades del mundo. Si el rayo empieza dentro de la esfera, t_enter negativo. Valor por referencia
    /// @param t_exit en que momento el rayo sale de la esfera, en unidades del mundo. Valor por referencia
    /// @return verdadero si intersectan (un rayo que roza, es decir, tangente, cuenta como intersectar) falso si no. Si la esfera está detrás del origen del rayo, devuelve false. Si false, t_enter y t_exit son inválidos.
    /// @pre longitud de la dirección del rayo al cuadrado = 1, es decir, dirección del rayo normalizada
    /// @pre radio de la esfera >= 0, con radio 0 se considera un punto
    inline bool intersect_ray_sphere(const Ray &r, const Sphere &s, f32 &t_enter, f32 &t_exit)
    {
        assert(nearly_equal(length_squared(r.d), 1.0f));
        assert(s.r >= 0);

        t_enter = -std::numeric_limits<f32>::infinity();
        t_exit = std::numeric_limits<f32>::infinity();

        const Vec3 m = r.o - s.c;
        const f32 b = dot(m, r.d);
        const Vec3 v = m - b * r.d;
        const f32 discriminant = power(s.r, 2) - dot(v, v);

        if (discriminant < 0)
        {
            return false;
        }

        const f32 discriminant_sqrt = std::sqrt(discriminant);

        t_enter = -b - discriminant_sqrt;
        t_exit = -b + discriminant_sqrt;

        return t_exit >= 0;
    }

    /// @brief Intersección de un rayo con un plano en el espacio 3D
    ///
    /// @param r Rayo con origen y dirección
    /// @param p Plano en el espacio 3D
    /// @param t momento en que el rayo atraviesa el plano, en unidades del mundo. Si está contenido en el plano, t = 0.0f
    /// @return true si el rayo atraviesa el plano o está contenido en él, false si no. Si false, t es inválido
    /// @pre longitud de la dirección del rayo al cuadrado = 1, es decir, dirección del rayo normalizada
    /// @pre longitud de la normal del plano al cuadrado = 1, es decir, plano con vector normal normalizado
    constexpr bool intersect_ray_plane(const Ray &r, const Plane &p, f32 &t)
    {
        assert(nearly_equal(length_squared(r.d), 1.0f));
        assert(nearly_equal(length_squared(p.n), 1.0f));

        const f32 n_d = dot(p.n, r.d);
        const f32 n_o = dot(p.n, r.o);

        if (nearly_equal(n_d, 0.0f, 1.0e-5f, 1.0e-15f))
        {
            t = 0.0f;
            return nearly_equal(n_o, p.k);
        }

        t = (p.k - n_o) / n_d;
        return t >= 0.0f;
    }
}
