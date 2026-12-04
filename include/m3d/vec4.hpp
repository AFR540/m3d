#pragma once
#include "core.hpp"
#include "vec3.hpp"
#include <cassert>
#include <cmath>
#include <algorithm>

namespace m3d
{
    /// @brief Vector de 4 componentes `f32`.
    ///
    /// En coordenadas homogéneas, w = 1 es un punto y w = 0 una dirección.
    ///
    /// `Vec4{}` es el vector cero.
    struct Vec4
    {
        f32 x{}, y{}, z{}, w{};

        constexpr Vec4() = default;
        constexpr Vec4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
        /// @brief Las 4 componentes iguales a `s`.
        ///
        /// Es `explicit` para que un `f32` no se convierta en vector sin querer.
        explicit constexpr Vec4(f32 s) : x(s), y(s), z(s), w(s) {}
        /// @brief Extiende un Vec3 con la `w`: 1 para un punto y 0 para una dirección.
        constexpr Vec4(const Vec3 &v, f32 w_) : x(v.x), y(v.y), z(v.z), w(w_) {}

        /// @brief Acceso por índice: 0 = x, 1 = y, 2 = z, 3 = w.
        /// @pre 0 <= i < 4 (assert en Debug).
        constexpr f32 &operator[](int i)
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
        constexpr const f32 &operator[](int i) const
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

        constexpr Vec4 &operator+=(const Vec4 &other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return *this;
        }

        constexpr Vec4 &operator-=(const Vec4 &other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return *this;
        }

        constexpr Vec4 &operator*=(f32 scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            w *= scalar;
            return *this;
        }

        /// @brief Divide cada componente entre `scalar`.
        ///
        /// Multiplica por el inverso: una división y varias multiplicaciones en lugar de
        /// varias divisiones. El resultado puede diferir en el último bit de dividir
        /// componente a componente, así que se compara con nearly_equal.
        /// @pre scalar != 0 (assert en Debug).
        constexpr Vec4 &operator/=(f32 scalar)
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

        /// @brief Igualdad exacta, componente a componente.
        ///
        /// Para resultados de cálculos con `float`, usar nearly_equal.
        bool operator==(const Vec4 &other) const = default;
    };

    constexpr Vec4 operator+(Vec4 a, const Vec4 &b)
    {
        return a += b;
    }

    constexpr Vec4 operator-(Vec4 a, const Vec4 &b)
    {
        return a -= b;
    }

    constexpr Vec4 operator-(Vec4 a)
    {
        return a *= -1.0f;
    }

    constexpr Vec4 operator*(Vec4 a, const f32 &b)
    {
        return a *= b;
    }

    constexpr Vec4 operator*(const f32 &b, Vec4 a)
    {
        return a *= b;
    }

    /// @brief Vector entre escalar, componente a componente.
    /// @pre b != 0 (assert de operator/=, en Debug).
    constexpr Vec4 operator/(Vec4 a, const f32 &b)
    {
        return a /= b;
    }

    /// @brief Mínimo componente a componente, por ejemplo para construir una AABB.
    constexpr Vec4 min(const Vec4 &a, const Vec4 &b)
    {
        return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z), std::min(a.w, b.w)};
    }

    /// @brief Máximo componente a componente.
    constexpr Vec4 max(const Vec4 &a, const Vec4 &b)
    {
        return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z), std::max(a.w, b.w)};
    }

    /// @brief Igualdad aproximada, componente a componente, con nearly_equal de `f32`.
    /// @param epsilon Tolerancia relativa.
    /// @param abs_eps Tolerancia absoluta, para valores cercanos a 0.
    /// @return true si todas las componentes son casi iguales.
    constexpr bool nearly_equal(const Vec4 &a, const Vec4 &b, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(a.x, b.x, epsilon, abs_eps) &&
               nearly_equal(a.y, b.y, epsilon, abs_eps) &&
               nearly_equal(a.z, b.z, epsilon, abs_eps) &&
               nearly_equal(a.w, b.w, epsilon, abs_eps);
    }

    /// @brief Producto escalar.
    ///
    /// Con dos vectores unitarios es el coseno del ángulo entre ellos.
    constexpr f32 dot(const Vec4 &v1, const Vec4 &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w;
    }

    /// @brief Longitud al cuadrado.
    ///
    /// Para comparar distancias basta con esta, y se ahorra la raíz cuadrada de length.
    constexpr f32 length_squared(const Vec4 &v)
    {
        return power(v.x, 2) + power(v.y, 2) + power(v.z, 2) + power(v.w, 2);
    }

    /// @brief Longitud (norma euclídea).
    inline f32 length(const Vec4 &v)
    {
        return std::sqrt(length_squared(v));
    }

    /// @brief Vector unitario con la misma dirección que `v`.
    /// @pre v no es el vector nulo (assert en Debug). Ver CONVENTIONS.md.
    inline Vec4 normalize(const Vec4 &v)
    {
        f32 lengthSquared = length_squared(v);
        assert(nearly_equal(lengthSquared, 0.0f, 1e-12f, 1e-12f) == false);
        f32 l = std::sqrt(lengthSquared);

        return Vec4{v.x / l, v.y / l, v.z / l, v.w / l};
    }

    /// @brief Refleja `v` respecto a la superficie de normal `n`: v - 2·dot(n, v)·n.
    /// @param n Normal de la superficie.
    /// @pre n unitaria (assert en Debug). Ver CONVENTIONS.md.
    constexpr Vec4 reflect(const Vec4 &v, const Vec4 &n)
    {
        assert(nearly_equal(length_squared(n), 1.0f));
        f32 d = dot(n, v);
        Vec4 normal = {2 * n.x * d, 2 * n.y * d, 2 * n.z * d, 2 * n.w * d};
        return {v.x - normal.x, v.y - normal.y, v.z - normal.z, v.w - normal.w};
    }

    /// @brief Distancia entre los puntos `a` y `b`.
    inline f32 distance(const Vec4 &a, const Vec4 &b)
    {
        Vec4 ab = {b.x - a.x, b.y - a.y, b.z - a.z, b.w - a.w};
        return length(ab);
    }

    /// @brief Vec3 con las componentes de `v` menos la de índice `i`.
    ///
    /// Sirve para sacar los menores 3x3 en determinant e inverse de Mat4.
    /// @pre 0 <= i < 4 (assert en Debug).
    constexpr Vec3 remove_component(const Vec4 &v, const int i)
    {
        assert(i >= 0 && i < 4);
        switch (i)
        {
        case 0:
            return {v.y, v.z, v.w};
        case 1:
            return {v.x, v.z, v.w};
        case 2:
            return {v.x, v.y, v.w};
        case 3:
            return {v.x, v.y, v.z};
        default:
            assert(false);
            return {v.y, v.z, v.w}; // This should never happen
        }
    }
}
