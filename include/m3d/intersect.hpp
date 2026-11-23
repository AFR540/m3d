#pragma once
#include "geometry.hpp"
#include "vec3.hpp"
#include <algorithm>
#include <cassert>
#include <limits>

namespace m3d
{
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
    };
}
