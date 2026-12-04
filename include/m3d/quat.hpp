#pragma once
#include "core.hpp"
#include "vec3.hpp"
#include "mat4.hpp"
#include <cassert>
#include <cmath>

namespace m3d
{
    /// @brief Quaternion para representar rotaciones.
    ///
    /// Se guarda como (x, y, z, w): la parte vectorial delante y la escalar, `w`,
    /// al final (ver CONVENTIONS.md). `Quat{}` es la identidad, (0, 0, 0, 1).
    /// Para representar una rotación tiene que ser unitario.
    struct Quat
    {
        f32 x{}, y{}, z{}, w{1.0f};

        constexpr Quat() = default;
        constexpr Quat(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}

        /// @brief Acceso por índice: 0 = x, 1 = y, 2 = z, 3 = w.
        /// @pre 0 <= i < 4 (assert en Debug).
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
        /// @brief Versión `const` del acceso por índice.
        /// @pre 0 <= i < 4 (assert en Debug).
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

        constexpr Quat &operator+=(const Quat &other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return *this;
        }

        constexpr Quat &operator-=(const Quat &other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return *this;
        }

        constexpr Quat &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            w *= scalar;
            return *this;
        }

        /// @brief Divide cada componente entre `scalar`, multiplicando por el inverso.
        /// @pre scalar != 0 (assert en Debug).
        constexpr Quat &operator/=(f32 scalar)
        {
            assert(scalar != 0.0f); // Prevent division by zero
            // Dividing by a scalar is equivalent to multiplying by its reciprocal
            // One division and four multiplications are generally faster than four divisions.
            // It has to be tested with nearly_equal because x *=(1.0f / scalar) might not be exactly equal to x /= scalar due to floating-point precision issues.
            f32 invScalar = 1.0f / scalar;
            x *= invScalar;
            y *= invScalar;
            z *= invScalar;
            w *= invScalar;
            return *this;
        }
    };

    constexpr Quat operator+(Quat a, const Quat &b)
    {
        return a += b;
    }

    constexpr Quat operator-(Quat a, const Quat &b)
    {
        return a -= b;
    }

    constexpr Quat operator-(Quat a)
    {
        return a *= -1.0f;
    }

    constexpr Quat operator*(Quat a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Quat operator*(const f32 &b, Quat a)
    {
        return a *= b;
    }

    /// @brief Producto de Hamilton: compone rotaciones.
    ///
    /// `a * b` aplica primero `b` y después `a`, como con matrices (ver CONVENTIONS.md).
    /// No es conmutativo.
    constexpr Quat operator*(const Quat &a, const Quat &b)
    {
        const Vec3 a3 = Vec3{a.x, a.y, a.z};
        const Vec3 b3 = Vec3{b.x, b.y, b.z};
        const Vec3 crossA3B3 = cross(a3, b3);

        return Quat{a.w * b.x + a.x * b.w + crossA3B3.x,
                    a.w * b.y + a.y * b.w + crossA3B3.y,
                    a.w * b.z + a.z * b.w + crossA3B3.z,
                    a.w * b.w - dot(a3, b3)};
    }

    /// @brief Quaternion entre escalar, componente a componente.
    /// @pre b != 0 (assert de operator/=, en Debug).
    constexpr Quat operator/(Quat a, const f32 &b)
    {
        return a /= b;
    }

    /// @brief Rotación de `rad` radianes sobre el eje `n`: (n·sin(rad/2), cos(rad/2)).
    /// @param n   Eje de giro.
    /// @param rad Ángulo en radianes. Positivo según la regla de la mano derecha.
    /// @pre n unitario (assert en Debug).
    inline Quat from_axis_angle(const Vec3 &n, f32 rad)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        const f32 s = std::sin(rad / 2.0f);
        const f32 w = std::cos(rad / 2.0f);

        return Quat{n.x * s, n.y * s, n.z * s, w};
    }

    /// @brief Producto escalar de las 4 componentes.
    ///
    /// Si es negativo, el camino corto hacia `v2` pasa por `-v2`, que es la misma
    /// rotación. slerp y nlerp lo usan para elegirlo.
    constexpr f32 dot(const Quat &v1, const Quat &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w;
    }

    /// @brief Conjugado: niega la parte vectorial.
    ///
    /// Con un quaternion unitario es la rotación inversa, y más barato que inverse.
    constexpr Quat conjugate(const Quat &q)
    {
        return {-q.x, -q.y, -q.z, q.w};
    }

    /// @brief Inversa general: conjugate(q) / |q|². Con un quaternion unitario basta conjugate.
    /// @pre q no es el quaternion nulo (assert en Debug).
    constexpr Quat inverse(const Quat &q)
    {
        f32 lengthSquared = dot(q, q);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        return conjugate(q) / lengthSquared;
    }

    /// @brief Quaternion unitario: la misma rotación, sin error acumulado de longitud.
    /// @pre q no es el quaternion nulo (assert en Debug).
    inline Quat normalize(const Quat &q)
    {
        f32 lengthSquared = dot(q, q);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Quat{q.x / l, q.y / l, q.z / l, q.w / l};
    }

    /// @brief Aplica la rotación de `q` al vector `v`.
    ///
    /// Equivale a q * v * conjugate(q), con `v` como quaternion puro, pero con dos
    /// productos vectoriales en lugar de dos productos de Hamilton.
    /// @pre q unitario (assert en Debug).
    constexpr Vec3 rotate(const Quat &q, const Vec3 &v)
    {
        assert(nearly_equal(dot(q, q), 1.0f));
        const Vec3 u{q.x, q.y, q.z};
        const Vec3 cross_uv = cross(u, v);

        return v + 2 * q.w * cross_uv + 2 * cross(u, cross_uv);
    }

    /// @brief Matriz de rotación equivalente: sus columnas son los ejes x, y, z rotados por `q`.
    /// @pre q unitario (assert de rotate, en Debug).
    constexpr Mat4 to_mat4(const Quat &q)
    {
        // rotate assert will detect unnormalized quat in debug mode
        return {
            {rotate(q, {1, 0, 0}), 0},
            {rotate(q, {0, 1, 0}), 0},
            {rotate(q, {0, 0, 1}), 0},
            {0, 0, 0, 1}};
    }

    /// @brief Igualdad aproximada, componente a componente.
    ///
    /// `q` y `-q` son la misma rotación, pero aquí no son casi iguales. Para comparar
    /// rotaciones, comparar to_mat4.
    constexpr bool nearly_equal(const Quat &a, const Quat &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps) &&
               nearly_equal(a.w, b.w, epsilon, abs_eps);
    }
}
