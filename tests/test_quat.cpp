#include <catch2/catch_test_macros.hpp>
#include <m3d/quat.hpp>

namespace
{
    // x² + y² + z² + w², calculado en el test porque Quat aun no tiene length
    constexpr m3d::f32 norm_squared(const m3d::Quat &q)
    {
        return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    }
}

TEST_CASE("Quat: Construccion", "[quat]")
{
    // Por defecto es la identidad, como Mat4
    const m3d::Quat identity;
    REQUIRE(identity.x == 0.0f);
    REQUIRE(identity.y == 0.0f);
    REQUIRE(identity.z == 0.0f);
    REQUIRE(identity.w == 1.0f);
    STATIC_REQUIRE(nearly_equal(m3d::Quat{}, m3d::Quat{0, 0, 0, 1}));

    // El constructor recibe (x, y, z, w), el mismo orden en que se guarda (al reves que GLM)
    const m3d::Quat q{1, 2, 3, 4};
    REQUIRE(q.x == 1.0f);
    REQUIRE(q.y == 2.0f);
    REQUIRE(q.z == 3.0f);
    REQUIRE(q.w == 4.0f);
}

TEST_CASE("Quat: nearly_equal", "[quat]")
{
    const m3d::Quat a{0.1f, 0.2f, 0.3f, 0.4f};

    REQUIRE(nearly_equal(a, a));
    REQUIRE(nearly_equal(a, m3d::Quat{0.1f, 0.2f, 0.3f, 0.4f + 1e-7f}));

    // Una componente distinta cada vez, para que no se escape ninguna sin comparar
    REQUIRE_FALSE(nearly_equal(a, m3d::Quat{0.5f, 0.2f, 0.3f, 0.4f}));
    REQUIRE_FALSE(nearly_equal(a, m3d::Quat{0.1f, 0.5f, 0.3f, 0.4f}));
    REQUIRE_FALSE(nearly_equal(a, m3d::Quat{0.1f, 0.2f, 0.5f, 0.4f}));
    REQUIRE_FALSE(nearly_equal(a, m3d::Quat{0.1f, 0.2f, 0.3f, 0.5f}));

    STATIC_REQUIRE(nearly_equal(m3d::Quat{}, m3d::Quat{0, 0, 0, 1}));
}

TEST_CASE("Quat: from_axis_angle", "[quat]")
{
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    SECTION("Angulo cero da la identidad con cualquier eje")
    {
        for (const m3d::Vec3 &axis : axes)
        {
            REQUIRE(nearly_equal(m3d::from_axis_angle(axis, 0.0f), m3d::Quat{}));
        }
    }

    SECTION("El resultado tiene norma 1")
    {
        const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(90.0f), m3d::radians(180.0f),
                                   m3d::radians(-45.0f), m3d::radians(270.0f)};

        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                REQUIRE(m3d::nearly_equal(norm_squared(m3d::from_axis_angle(axis, angle)), 1.0f));
            }
        }
    }

    SECTION("Valores contra papel")
    {
        // El q1 del manual: 90 grados sobre Y. Parte vectorial sin(45)*n, escalar cos(45)
        const m3d::f32 h = 0.70710678f; // raiz(2)/2
        REQUIRE(nearly_equal(m3d::from_axis_angle({0, 1, 0}, m3d::radians(90.0f)), m3d::Quat{0, h, 0, h}));

        // 180 grados sobre X: todo el peso pasa al eje y w = cos(90) = 0
        REQUIRE(nearly_equal(m3d::from_axis_angle({1, 0, 0}, m3d::radians(180.0f)), m3d::Quat{1, 0, 0, 0}));
    }
}

TEST_CASE("Quat: Producto de quaternions", "[quat]")
{
    const m3d::Quat qx = m3d::from_axis_angle({1, 0, 0}, m3d::radians(90.0f));
    const m3d::Quat qy = m3d::from_axis_angle({0, 1, 0}, m3d::radians(90.0f));
    const m3d::Quat qn = m3d::from_axis_angle(m3d::normalize(m3d::Vec3{1, 2, 3}), m3d::radians(30.0f));

    SECTION("La identidad es neutra por los dos lados")
    {
        for (const m3d::Quat &q : {qx, qy, qn})
        {
            REQUIRE(nearly_equal(q * m3d::Quat{}, q));
            REQUIRE(nearly_equal(m3d::Quat{} * q, q));
        }

        STATIC_REQUIRE(nearly_equal(m3d::Quat{} * m3d::Quat{}, m3d::Quat{}));
    }

    SECTION("Dos giros sobre el mismo eje suman sus angulos")
    {
        // Con ejes paralelos el cross de las partes vectoriales es cero:
        // este caso no detecta errores en ese termino, eso lo hace la comparacion con GLM
        const m3d::Vec3 n = m3d::normalize(m3d::Vec3{1, 2, 3});
        const m3d::Quat a = m3d::from_axis_angle(n, m3d::radians(40.0f));
        const m3d::Quat b = m3d::from_axis_angle(n, m3d::radians(70.0f));

        REQUIRE(nearly_equal(a * b, m3d::from_axis_angle(n, m3d::radians(110.0f))));
    }

    SECTION("No es conmutativo con ejes no paralelos")
    {
        REQUIRE_FALSE(nearly_equal(qy * qx, qx * qy));
    }
}
