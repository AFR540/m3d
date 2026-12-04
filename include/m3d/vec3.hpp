#pragma once
#include "core.hpp"
#include <cassert>
#include <cmath>
#include <algorithm>

namespace m3d
{
    /// @brief Vector de 3 componentes `f32`.
    ///
    /// Sirve para posiciones, direcciones y normales.
    ///
    /// `Vec3{}` es el vector cero.
    struct Vec3
    {
        f32 x{}, y{}, z{};

        constexpr Vec3() = default;
        constexpr Vec3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
        /// @brief Las 3 componentes iguales a `s`.
        ///
        /// Es `explicit` para que un `f32` no se convierta en vector sin querer.
        explicit constexpr Vec3(f32 s) : x(s), y(s), z(s) {}

        /// @brief Acceso por índice: 0 = x, 1 = y, 2 = z.
        /// @pre 0 <= i < 3 (assert en Debug).
        constexpr f32 &operator[](int i)
        {
            assert(i >= 0 && i < 3);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            default:
                assert(false);
                return x; // This should never happen
            }
        }
        /// @brief Versión `const` del acceso por índice.
        /// @pre 0 <= i < 3 (assert en Debug).
        constexpr const f32 &operator[](int i) const
        {
            assert(i >= 0 && i < 3);
            switch (i)
            {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            default:
                assert(false);
                return x; // This should never happen
            }
        }

        constexpr Vec3 &operator+=(const Vec3 &other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }

        constexpr Vec3 &operator-=(const Vec3 &other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }

        constexpr Vec3 &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }

        /// @brief Divide cada componente entre `scalar`.
        ///
        /// Multiplica por el inverso: una división y varias multiplicaciones en lugar de
        /// varias divisiones. El resultado puede diferir en el último bit de dividir
        /// componente a componente, así que se compara con nearly_equal.
        /// @pre scalar != 0 (assert en Debug).
        constexpr Vec3 &operator/=(f32 scalar)
        {
            assert(scalar != 0.0f); // Prevent division by zero
            // Dividing by a scalar is equivalent to multiplying by its reciprocal
            // One division and three multiplications are generally faster than three divisions.
            // It has to be tested with nearly_equal because x *=(1.0f / scalar) might not be exactly equal to x /= scalar due to floating-point precision issues.
            f32 invScalar = 1.0f / scalar;
            x *= invScalar;
            y *= invScalar;
            z *= invScalar;
            return *this;
        }

        /// @brief Igualdad exacta, componente a componente.
        ///
        /// Para resultados de cálculos con `float`, usar nearly_equal.
        bool operator==(const Vec3 &other) const = default;
    };

    constexpr Vec3 operator+(Vec3 a, const Vec3 &b)
    {
        return a += b;
    }

    constexpr Vec3 operator-(Vec3 a, const Vec3 &b)
    {
        return a -= b;
    }

    constexpr Vec3 operator-(Vec3 a)
    {
        return a *= -1.0f;
    }

    constexpr Vec3 operator*(Vec3 a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Vec3 operator*(const f32 &b, Vec3 a)
    {
        return a *= b;
    }

    /// @brief Vector entre escalar, componente a componente.
    /// @pre b != 0 (assert de operator/=, en Debug).
    constexpr Vec3 operator/(Vec3 a, const f32 &b)
    {
        return a /= b;
    }

    /// @brief Mínimo componente a componente, por ejemplo para construir una AABB.
    constexpr Vec3 min(const Vec3 &a, const Vec3 &b)
    {
        return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
    }

    /// @brief Máximo componente a componente.
    constexpr Vec3 max(const Vec3 &a, const Vec3 &b)
    {
        return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
    }

    /// @brief Igualdad aproximada, componente a componente, con nearly_equal de `f32`.
    /// @param epsilon Tolerancia relativa.
    /// @param abs_eps Tolerancia absoluta, para valores cercanos a 0.
    /// @return true si todas las componentes son casi iguales.
    constexpr bool nearly_equal(const Vec3 &a, const Vec3 &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps);
    }

    /// @brief Producto escalar.
    ///
    /// Con dos vectores unitarios es el coseno del ángulo entre ellos.
    constexpr f32 dot(const Vec3 &v1, const Vec3 &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }

    /// @brief Longitud al cuadrado.
    ///
    /// Para comparar distancias basta con esta, y se ahorra la raíz cuadrada de length.
    constexpr f32 length_squared(const Vec3 &v)
    {
        return power(v.x, 2) + power(v.y, 2) + power(v.z, 2);
    }

    /// @brief Longitud (norma euclídea).
    inline f32 length(const Vec3 &v)
    {
        return std::sqrt(length_squared(v));
    }

    /// @brief Vector unitario con la misma dirección que `v`.
    /// @pre v no es el vector nulo (assert en Debug). Ver CONVENTIONS.md.
    inline Vec3 normalize(const Vec3 &v)
    {
        f32 lengthSquared = length_squared(v);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Vec3{v.x / l, v.y / l, v.z / l};
    }

    /// @brief Producto vectorial: perpendicular a `v1` y a `v2`.
    ///
    /// Sigue la regla de la mano derecha: cross(x, y) = z. Su longitud es el área
    /// del paralelogramo que forman los dos vectores, y es 0 si son paralelos.
    constexpr Vec3 cross(const Vec3 &v1, const Vec3 &v2)
    {
        return {
            v1.y * v2.z - v1.z * v2.y,
            v1.z * v2.x - v1.x * v2.z,
            v1.x * v2.y - v1.y * v2.x};
    }

    /// @brief Refleja `v` respecto a la superficie de normal `n`: v - 2·dot(n, v)·n.
    /// @param n Normal de la superficie.
    /// @pre n unitaria (assert en Debug). Ver CONVENTIONS.md.
    constexpr Vec3 reflect(const Vec3 &v, const Vec3 &n)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        f32 d = dot(n, v);
        Vec3 normal = {2 * n.x * d, 2 * n.y * d, 2 * n.z * d};
        return {v.x - normal.x, v.y - normal.y, v.z - normal.z};
    }

    /// @brief Distancia entre los puntos `a` y `b`.
    inline f32 distance(const Vec3 &a, const Vec3 &b)
    {
        Vec3 ab = {b.x - a.x, b.y - a.y, b.z - a.z};
        return length(ab);
    }
}
