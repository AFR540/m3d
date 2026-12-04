#pragma once
#include "core.hpp"
#include "mat3.hpp"
#include "vec4.hpp"
#include <cassert>
#include <cmath>

namespace m3d
{
    /// @brief Matriz 4x4 de `f32`, guardada por columnas (column-major), como OpenGL y GLM.
    ///
    /// `Mat4{}` es la identidad. Actúa sobre vectores columna: `M * v`, así que
    /// en `P * V * M` la primera transformación que se aplica es la de la derecha.
    struct Mat4
    {
        Vec4 cols[4];

        constexpr Mat4() : cols{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}} {};
        constexpr Mat4(Vec4 a, Vec4 b, Vec4 c, Vec4 d) : cols{a, b, c, d} {};

        bool operator==(const Mat4 &other) const = default;
    };

    /// @brief Identidad 4x4.
    constexpr Mat4 identity()
    {
        return Mat4{};
    }

    /// @brief Matriz por vector: combinación de las columnas con las componentes de `v`.
    constexpr Vec4 operator*(const Mat4 &m, const Vec4 &v)
    {
        return m.cols[0] * v.x + m.cols[1] * v.y + m.cols[2] * v.z + m.cols[3] * v.w;
    }

    /// @brief Producto de matrices: `m1 * m2` aplica primero `m2` y después `m1`.
    constexpr Mat4 operator*(const Mat4 &m1, const Mat4 &m2)
    {
        return {{m1 * m2.cols[0]}, {m1 * m2.cols[1]}, {m1 * m2.cols[2]}, {m1 * m2.cols[3]}};
    }

    /// @brief Traslación por `t`, que va en la cuarta columna.
    ///
    /// Mueve los puntos (w = 1) y no afecta a las direcciones (w = 0).
    constexpr Mat4 translate(const Vec3 &t)
    {
        return {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {t, 1}};
    }

    /// @brief Escala por eje. Una escala negativa refleja.
    constexpr Mat4 scale(const Vec3 &s)
    {
        return {{s.x, 0, 0, 0}, {0, s.y, 0, 0}, {0, 0, s.z, 0}, {0, 0, 0, 1}};
    }

    /// @brief Rotación de `rad` radianes sobre el eje x.
    ///
    /// Regla de la mano derecha: con el pulgar hacia +x, un ángulo positivo
    /// gira en el sentido en que se cierran los dedos (de +y hacia +z).
    inline Mat4 rotate_x(f32 rad)
    {
        return {{1, 0, 0, 0},
                {0, std::cos(rad), std::sin(rad), 0},
                {0, -std::sin(rad), std::cos(rad), 0},
                {0, 0, 0, 1}};
    }

    /// @brief Rotación de `rad` radianes sobre el eje y (de +z hacia +x).
    ///
    /// Regla de la mano derecha, como rotate_x.
    inline Mat4 rotate_y(f32 rad)
    {
        return {{std::cos(rad), 0, -std::sin(rad), 0},
                {0, 1, 0, 0},
                {std::sin(rad), 0, std::cos(rad), 0},
                {0, 0, 0, 1}};
    }

    /// @brief Rotación de `rad` radianes sobre el eje z (de +x hacia +y).
    ///
    /// Regla de la mano derecha, como rotate_x.
    inline Mat4 rotate_z(f32 rad)
    {
        return {{std::cos(rad), std::sin(rad), 0, 0},
                {-std::sin(rad), std::cos(rad), 0, 0},
                {0, 0, 1, 0},
                {0, 0, 0, 1}};
    }

    /// @brief Determinante, desarrollado por la primera columna con menores 3x3.
    constexpr f32 determinant(const Mat4 &m)
    {
        return m.cols[0].x * determinant(Mat3{remove_component(m.cols[1], 0), remove_component(m.cols[2], 0), remove_component(m.cols[3], 0)}) -
               m.cols[0].y * determinant(Mat3{remove_component(m.cols[1], 1), remove_component(m.cols[2], 1), remove_component(m.cols[3], 1)}) +
               m.cols[0].z * determinant(Mat3{remove_component(m.cols[1], 2), remove_component(m.cols[2], 2), remove_component(m.cols[3], 2)}) -
               m.cols[0].w * determinant(Mat3{remove_component(m.cols[1], 3), remove_component(m.cols[2], 3), remove_component(m.cols[3], 3)});
    }

    /// @brief Traspuesta: las columnas pasan a ser filas.
    ///
    /// En una rotación pura es la inversa, y look_at lo aprovecha.
    constexpr Mat4 transpose(const Mat4 &m)
    {
        return {{m.cols[0].x, m.cols[1].x, m.cols[2].x, m.cols[3].x},
                {m.cols[0].y, m.cols[1].y, m.cols[2].y, m.cols[3].y},
                {m.cols[0].z, m.cols[1].z, m.cols[2].z, m.cols[3].z},
                {m.cols[0].w, m.cols[1].w, m.cols[2].w, m.cols[3].w}};
    }

    /// @brief Producto vectorial generalizado de tres Vec4: perpendicular a los tres.
    ///
    /// Da los cofactores con los que inverse calcula la inversa.
    constexpr Vec4 cross(const Vec4 &vec1, const Vec4 &vec2, const Vec4 &vec3)
    {
        return {
            determinant(Mat3{remove_component(vec1, 0), remove_component(vec2, 0), remove_component(vec3, 0)}),
            -determinant(Mat3{remove_component(vec1, 1), remove_component(vec2, 1), remove_component(vec3, 1)}),
            determinant(Mat3{remove_component(vec1, 2), remove_component(vec2, 2), remove_component(vec3, 2)}),
            -determinant(Mat3{remove_component(vec1, 3), remove_component(vec2, 3), remove_component(vec3, 3)})};
    }

    /// @brief Inversa general por cofactores, no solo para matrices afines.
    /// @pre determinante distinto de 0 (assert en Debug). Ver CONVENTIONS.md.
    constexpr Mat4 inverse(const Mat4 &m)
    {
        const f32 det = determinant(m);
        assert(!nearly_equal(det, 0.0f, 1e-5f, 1e-12f));
        const f32 det_1 = 1.0f / det;

        return transpose(Mat4{
            cross(m.cols[1], m.cols[2], m.cols[3]) * det_1,
            -cross(m.cols[0], m.cols[2], m.cols[3]) * det_1,
            cross(m.cols[0], m.cols[1], m.cols[3]) * det_1,
            -cross(m.cols[0], m.cols[1], m.cols[2]) * det_1});
    }

    /// @brief Matriz de vista: lleva el mundo al espacio de cámara, con la cámara en
    /// el origen mirando hacia -z.
    /// @param eye    Posición de la cámara.
    /// @param center Punto al que mira.
    /// @param up     Dirección aproximada de arriba. No hace falta que sea
    ///               perpendicular a la de visión.
    /// @pre center != eye, y up no paralelo a center - eye (los detecta el assert
    ///      de normalize, en Debug).
    inline Mat4 look_at(const Vec3 &eye, const Vec3 &center, const Vec3 &up)
    {
        const Vec3 f = normalize(center - eye);
        const Vec3 r = normalize(cross(f, up));
        const Vec3 u = cross(r, f);

        const Mat4 R = {{r, 0}, {u, 0}, {-f, 0}, {0, 0, 0, 1}};

        return transpose(R) * translate(-eye);
    }

    // fov_y se espra en radianes
    /// @brief Matriz de proyección en perspectiva, con profundidad en NDC [0, 1].
    ///
    /// La cámara mira hacia -z, como en look_at. Tras la división de perspectiva,
    /// el plano near da z = 0 y el far z = 1 (ver CONVENTIONS.md).
    /// @param fov_y  Campo de visión vertical, en radianes.
    /// @param aspect Ancho / alto del viewport.
    /// @param z_near Distancia al plano near, positiva.
    /// @param z_far  Distancia al plano far.
    /// @return La matriz de proyección, que deja w_clip = -z_vista.
    /// @pre 0 < fov_y < pi, aspect > 0 y 0 < z_near < z_far (assert en Debug).
    inline Mat4 perspective(const f32 fov_y, const f32 aspect, const f32 z_near, const f32 z_far)
    {
        assert(fov_y > 0.0f && fov_y < kPi);
        assert(z_near > 0.0f);
        assert(z_near < z_far);
        assert(aspect > 0.0f);

        const f32 s = 1.0f / std::tan(fov_y / 2.0f);
        const f32 A = z_far / (z_near - z_far);
        const f32 B = z_far * z_near / (z_near - z_far);

        return {{s / aspect, 0, 0, 0},
                {0, s, 0, 0},
                {0, 0, A, -1},
                {0, 0, B, 0}};
    }

    /// @brief Matriz de proyección ortográfica, con profundidad en NDC [0, 1] como perspective.
    ///
    /// Lleva la caja [left, right] x [bottom, top] x [-z_near, -z_far] del espacio
    /// de vista al volumen de NDC. No hay división de perspectiva: w sigue siendo 1.
    /// @pre right != left, top != bottom y z_near < z_far (assert en Debug).
    constexpr Mat4 orthographic(const f32 left, const f32 right, const f32 bottom, const f32 top, const f32 z_near, const f32 z_far)
    {
        assert(!nearly_equal(right - left, 0.0f));
        assert(!nearly_equal(top - bottom, 0.0f));
        assert(z_near < z_far);

        const f32 C = 1.0f / (z_near - z_far);
        const f32 D = z_near / (z_near - z_far);
        const f32 E = 2.0f / (right - left);
        const f32 F = -(right + left) / (right - left);
        const f32 G = 2.0f / (top - bottom);
        const f32 H = -(top + bottom) / (top - bottom);

        return {{E, 0, 0, 0}, {0, G, 0, 0}, {0, 0, C, 0}, {F, H, D, 1.0f}};
    }

    /// @brief Igualdad aproximada, columna a columna.
    constexpr bool nearly_equal(const Mat4 &m1, const Mat4 &m2, f32 epsilon = 1e-5f, f32 abs_eps = 1e-5f)
    {
        return nearly_equal(m1.cols[0], m2.cols[0], epsilon, abs_eps) &&
               nearly_equal(m1.cols[1], m2.cols[1], epsilon, abs_eps) &&
               nearly_equal(m1.cols[2], m2.cols[2], epsilon, abs_eps) &&
               nearly_equal(m1.cols[3], m2.cols[3], epsilon, abs_eps);
    }
}
