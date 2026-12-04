#pragma once
#include <algorithm>

/// @brief Biblioteca de matemáticas 3D
namespace m3d
{
    /// @brief Tipo escalar de toda la biblioteca: m3d solo trabaja con `float`.
    using f32 = float;

    /// @brief π en `float`.
    inline constexpr f32 kPi = 3.14159265358979323846f;
    inline constexpr f32 kTwoPi = 2.0f * kPi;
    inline constexpr f32 kDegToRad = kPi / 180.0f;
    inline constexpr f32 kRadToDeg = 180.0f / kPi;

    /// @brief Grados a radianes. Las funciones de m3d que reciben ángulos esperan radianes.
    constexpr f32 radians(f32 deg) { return deg * kDegToRad; }
    /// @brief Radianes a grados.
    constexpr f32 degrees(f32 rad) { return rad * kRadToDeg; }

    /// @brief Valor absoluto `constexpr`: std::abs para `float` no lo es en C++20.
    constexpr f32 absolute(f32 x)
    {
        if (x >= 0.0f)
            return x;
        return -x;
    }

    /// @brief `x` elevado a un exponente entero, multiplicando en un bucle.
    ///
    /// Es `constexpr`, a diferencia de std::pow. Solo para exp >= 0: con un
    /// exponente negativo devuelve 1, no 1/x^n.
    constexpr f32 power(f32 x, int exp)
    {
        f32 count{1.0f};
        for (int i = 0; i < exp; i++)
        {
            count = count * x;
        }

        return count;
    }

    /// @brief Comparación aproximada de `float`, con tolerancia absoluta y relativa.
    ///
    /// La absoluta cubre los valores cercanos a 0, donde una tolerancia relativa
    /// sería casi nula. La relativa escala con la magnitud de los valores.
    /// @param epsilon Tolerancia relativa a max(|x|, |y|).
    /// @param abs_eps Tolerancia absoluta.
    /// @return true si |x - y| < abs_eps o |x - y| <= epsilon·max(|x|, |y|).
    constexpr bool nearly_equal(f32 x, f32 y, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        f32 diff = m3d::absolute(x - y);
        if (diff < abs_eps)
            return true;
        return diff <= epsilon * std::max(m3d::absolute(x), m3d::absolute(y));
    }
}
