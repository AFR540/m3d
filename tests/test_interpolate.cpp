#include <catch2/catch_test_macros.hpp>
#include <m3d/interpolate.hpp>
#include <m3d/quat.hpp>
#include <cmath>
#include <vector>

namespace
{
    // Quat no tiene length: la norma se calcula aqui con dot, que ya esta probado en test_quat
    m3d::f32 norm(const m3d::Quat &q)
    {
        return std::sqrt(m3d::dot(q, q));
    }

    bool is_finite(const m3d::Quat &q)
    {
        return std::isfinite(q.x) && std::isfinite(q.y) && std::isfinite(q.z) && std::isfinite(q.w);
    }

    // Rejilla de rotaciones para los tests por pares. 200 y 270 grados dan w < 0, asi que
    // emparejados con giros pequenos dan dot < 0 y obligan a pasar por el camino corto
    std::vector<m3d::Quat> rotation_grid()
    {
        const m3d::Vec3 axes[] = {
            {0, 1, 0},
            m3d::normalize(m3d::Vec3{1, 2, 3}),
            m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
        };
        const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(90.0f),
                                   m3d::radians(-45.0f), m3d::radians(200.0f), m3d::radians(270.0f)};

        std::vector<m3d::Quat> grid;
        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                grid.push_back(m3d::from_axis_angle(axis, angle));
            }
        }
        return grid;
    }

    const m3d::f32 ts[] = {0.0f, 0.25f, 0.37f, 0.5f, 0.75f, 1.0f};
}

TEST_CASE("Interpolate: lerp de Quat", "[interpolate]")
{
    // lerp es la rama de slerp para cuaterniones casi iguales: si falla, falla slerp en ese caso
    constexpr m3d::Quat a{1, 2, 3, 4};
    constexpr m3d::Quat b{5, -6, 7, -8};

    SECTION("Valores contra papel: extremos y punto medio")
    {
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.0f), a));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 1.0f), b));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.5f), m3d::Quat{3, -2, 5, -2}));
    }

    SECTION("t = 0.25 pesa tres veces mas el primero: detecta (1-t) y t intercambiados")
    {
        // Con los pesos cruzados, t = 0.5 pasaria en verde porque los dos pesos son iguales
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.25f), m3d::Quat{2, 0, 4, 1}));
    }
}

TEST_CASE("Interpolate: slerp", "[interpolate]")
{
    const std::vector<m3d::Quat> grid = rotation_grid();

    SECTION("Criterio del manual: slerp(q, q, t) == q")
    {
        // dot(q, q) es 1 o queda a una marca del float de 1: este test pasa por la rama de lerp,
        // que es la que evita el 0/0 de sin(0) en el denominador
        for (const m3d::Quat &q : grid)
        {
            for (const m3d::f32 t : ts)
            {
                const m3d::Quat s = m3d::slerp(q, q, t);
                CAPTURE(q.x, q.y, q.z, q.w, t);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(nearly_equal(s, q));
            }
        }
    }

    SECTION("Criterio del manual: slerp(q0, q1, 0) == q0")
    {
        // Extremo t = 0, por componentes y sobre todos los pares de la rejilla, incluidos los de
        // dot < 0. Por que aqui basta comparar componentes, y en t = 1 no, es la pregunta del dia
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::Quat s = m3d::slerp(q0, q1, 0.0f);
                CAPTURE(q0.x, q0.y, q0.z, q0.w);
                CAPTURE(q1.x, q1.y, q1.z, q1.w);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(nearly_equal(s, q0));
            }
        }
    }

    SECTION("Criterio del manual: slerp(q0, q1, 1) == q1, comparando ROTACIONES")
    {
        // Pregunta del dia. Con t = 1 los pesos son 0 y 1 y slerp devuelve q1 * shortPath: en los
        // pares con dot < 0 eso es -q1, la misma rotacion con los cuatro signos cambiados.
        // nearly_equal(Quat, Quat) compara componentes y diria que no. Se compara lo que hacen:
        // to_mat4, cuyas entradas son productos de dos componentes (el signo se cancela), y rotate
        // sobre los tres ejes de la base, que es una via independiente de to_mat4
        int component_mismatches = 0;
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::Quat s = m3d::slerp(q0, q1, 1.0f);
                CAPTURE(q0.x, q0.y, q0.z, q0.w);
                CAPTURE(q1.x, q1.y, q1.z, q1.w);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(nearly_equal(m3d::to_mat4(s), m3d::to_mat4(q1)));
                REQUIRE(nearly_equal(m3d::rotate(s, {1, 0, 0}), m3d::rotate(q1, {1, 0, 0})));
                REQUIRE(nearly_equal(m3d::rotate(s, {0, 1, 0}), m3d::rotate(q1, {0, 1, 0})));
                REQUIRE(nearly_equal(m3d::rotate(s, {0, 0, 1}), m3d::rotate(q1, {0, 0, 1})));
                if (!nearly_equal(s, q1))
                {
                    ++component_mismatches;
                }
            }
        }
        // Documenta la trampa: con la comparacion por componentes del manual, este test fallaria
        REQUIRE(component_mismatches > 0);
    }

    SECTION("Criterio del manual: length(slerp(q0, q1, 0.37f)) == 1")
    {
        // Slerp recorre el arco de la esfera unidad, no la cuerda: el resultado es una rotacion
        // sin normalizar. Con pesos mal calculados la norma se va de 1 aunque la direccion cuadre
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::Quat s = m3d::slerp(q0, q1, 0.37f);
                CAPTURE(q0.x, q0.y, q0.z, q0.w);
                CAPTURE(q1.x, q1.y, q1.z, q1.w);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(m3d::nearly_equal(norm(s), 1.0f));
            }
        }
    }

    SECTION("La rejilla contiene pares con dot < 0")
    {
        // Sin esto, los tests anteriores podrian pasar sin haber ejercitado nunca el camino corto
        int negative_pairs = 0;
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                if (m3d::dot(q0, q1) < 0.0f)
                {
                    ++negative_pairs;
                }
            }
        }
        REQUIRE(negative_pairs > 0);
    }

    SECTION("Velocidad angular constante: el angulo recorrido desde q0 es t * omega")
    {
        // Es la propiedad que define slerp y la que nlerp no cumple. omega sale del dot ya
        // corregido por el camino corto, asi que vale tambien para los pares con dot < 0
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::f32 omega = std::acos(std::fmin(std::fabs(m3d::dot(q0, q1)), 1.0f));
                for (const m3d::f32 t : ts)
                {
                    const m3d::Quat s = m3d::slerp(q0, q1, t);
                    CAPTURE(q0.x, q0.y, q0.z, q0.w);
                    CAPTURE(q1.x, q1.y, q1.z, q1.w);
                    CAPTURE(t, omega);
                    REQUIRE(m3d::nearly_equal(m3d::dot(q0, s), std::cos(t * omega)));
                }
            }
        }
    }

    SECTION("Casi iguales: el resultado es finito, unitario y no NaN")
    {
        // Dos giros separados 1e-4 rad dan un dot que se redondea a 1: sin la rama de lerp, la
        // formula haria sin(0) / sin(0)
        const m3d::Vec3 axis = m3d::normalize(m3d::Vec3{1, 2, 3});
        const m3d::Quat q0 = m3d::from_axis_angle(axis, m3d::radians(30.0f));
        const m3d::Quat q1 = m3d::from_axis_angle(axis, m3d::radians(30.0f) + 1e-4f);
        for (const m3d::f32 t : ts)
        {
            const m3d::Quat s = m3d::slerp(q0, q1, t);
            CAPTURE(t, s.x, s.y, s.z, s.w);
            REQUIRE(is_finite(s));
            REQUIRE(m3d::nearly_equal(norm(s), 1.0f));
            REQUIRE(nearly_equal(s, q0, 1e-4f, 1e-4f));
        }
    }

    SECTION("q y -q son la misma rotacion: slerp(q, -q, t) es q, y no el cuaternion cero")
    {
        // dot = -1. El camino corto lo convierte en slerp(q, q, t). Si la rama de casi iguales
        // mirara el dot sin corregir, lerp recibiria q y -q sin negar: lo que da eso es la
        // pregunta 3 de nlerp
        for (const m3d::Quat &q : grid)
        {
            for (const m3d::f32 t : ts)
            {
                const m3d::Quat s = m3d::slerp(q, -q, t);
                CAPTURE(q.x, q.y, q.z, q.w, t);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(is_finite(s));
                REQUIRE(nearly_equal(s, q));
            }
        }
    }

    SECTION("t fuera de [0, 1] extrapola por el mismo arco, como GLM (decision del 12 nov 2026)")
    {
        // Entre la identidad y 90 grados sobre Y hay omega = 45 grados en 4D. t = 2 avanza 90
        // grados en 4D, que son 180 de rotacion; t = -1 retrocede hasta -90 grados de rotacion
        const m3d::Vec3 y{0, 1, 0};
        const m3d::Quat q1 = m3d::from_axis_angle(y, m3d::radians(90.0f));
        REQUIRE(nearly_equal(m3d::slerp(m3d::Quat{}, q1, 2.0f), m3d::from_axis_angle(y, m3d::radians(180.0f))));
        REQUIRE(nearly_equal(m3d::slerp(m3d::Quat{}, q1, -1.0f), m3d::from_axis_angle(y, m3d::radians(-90.0f))));
    }
}

TEST_CASE("Interpolate: slerp, prediccion en papel del 12 nov 2026", "[interpolate]")
{
    // Prediccion escrita a mano ANTES de implementar slerp. q1 = 90 grados sobre Y
    const m3d::Vec3 y{0, 1, 0};
    const m3d::Quat q1 = m3d::from_axis_angle(y, m3d::radians(90.0f));

    SECTION("(a) slerp(Quat{}, q1, 0.5) = (0, 0.3827, 0, 0.9239): 45 grados sobre Y")
    {
        const m3d::Quat s = m3d::slerp(m3d::Quat{}, q1, 0.5f);
        CAPTURE(s.x, s.y, s.z, s.w);
        // Contra el papel, con la tolerancia de los cuatro decimales a los que se redondeo
        REQUIRE(nearly_equal(s, m3d::Quat{0, 0.3827f, 0, 0.9239f}, 1e-4f, 1e-4f));
        // Contra from_axis_angle de 45 grados, con la tolerancia de siempre: la mitad del giro
        REQUIRE(nearly_equal(s, m3d::from_axis_angle(y, m3d::radians(45.0f))));
        // Y lo que hace: X girado 45 grados sobre Y va a (cos 45, 0, -sin 45)
        REQUIRE(nearly_equal(m3d::rotate(s, {1, 0, 0}), m3d::Vec3{0.70710678f, 0, -0.70710678f}));
    }

    SECTION("(b) slerp(Quat{}, -q1, 0.5) con camino corto es (a), no el camino largo")
    {
        const m3d::Quat s = m3d::slerp(m3d::Quat{}, -q1, 0.5f);
        CAPTURE(s.x, s.y, s.z, s.w);
        // b2: al negar -q1 queda slerp(Quat{}, q1, 0.5), el mismo cuaternion que en (a)
        REQUIRE(nearly_equal(s, m3d::from_axis_angle(y, m3d::radians(45.0f))));
        // b1, el camino largo calculado en papel: (0, -0.9239, 0, 0.3827), -135 grados sobre Y.
        // Si slerp no negara, saldria esto
        REQUIRE_FALSE(nearly_equal(s, m3d::Quat{0, -0.9239f, 0, 0.3827f}, 1e-3f, 1e-3f));
        REQUIRE_FALSE(nearly_equal(m3d::rotate(s, {1, 0, 0}), m3d::rotate(m3d::Quat{0, -0.9238795f, 0, 0.3826834f}, {1, 0, 0}), 1e-3f, 1e-3f));
    }
}

TEST_CASE("Interpolate: nlerp", "[interpolate]")
{
    const std::vector<m3d::Quat> grid = rotation_grid();

    SECTION("nlerp(q, q, t) == q")
    {
        for (const m3d::Quat &q : grid)
        {
            for (const m3d::f32 t : ts)
            {
                const m3d::Quat s = m3d::nlerp(q, q, t);
                CAPTURE(q.x, q.y, q.z, q.w, t);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(nearly_equal(s, q));
            }
        }
    }

    SECTION("nlerp(q0, q1, 0) == q0")
    {
        // El mismo extremo que slerp, por componentes y con pares de dot < 0
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::Quat s = m3d::nlerp(q0, q1, 0.0f);
                CAPTURE(q0.x, q0.y, q0.z, q0.w);
                CAPTURE(q1.x, q1.y, q1.z, q1.w);
                REQUIRE(nearly_equal(s, q0));
            }
        }
    }

    SECTION("El resultado es unitario para todo t")
    {
        // Es lo que anade normalize sobre lerp: la cuerda pasa por dentro de la esfera, y sin
        // normalizar el punto medio de dos giros separados tendria norma menor que 1
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                for (const m3d::f32 t : ts)
                {
                    const m3d::Quat s = m3d::nlerp(q0, q1, t);
                    CAPTURE(q0.x, q0.y, q0.z, q0.w);
                    CAPTURE(q1.x, q1.y, q1.z, q1.w);
                    CAPTURE(t, s.x, s.y, s.z, s.w);
                    REQUIRE(m3d::nearly_equal(norm(s), 1.0f));
                }
            }
        }
    }

    SECTION("En t = 0.5 coincide con slerp para cualquier par")
    {
        // Por simetria, el punto medio de la cuerda normalizado cae en el punto medio del arco.
        // Solo se cumple si las dos cogen el mismo camino corto: si nlerp no negara, en los pares
        // con dot < 0 iria hacia el otro lado
        for (const m3d::Quat &q0 : grid)
        {
            for (const m3d::Quat &q1 : grid)
            {
                const m3d::Quat n = m3d::nlerp(q0, q1, 0.5f);
                const m3d::Quat s = m3d::slerp(q0, q1, 0.5f);
                CAPTURE(q0.x, q0.y, q0.z, q0.w);
                CAPTURE(q1.x, q1.y, q1.z, q1.w);
                CAPTURE(n.x, n.y, n.z, n.w);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(nearly_equal(n, s));
            }
        }
    }

    SECTION("Fuera del punto medio NO coincide con slerp: la velocidad no es constante")
    {
        // Identidad frente a 180 grados sobre Y: omega = 90 grados en 4D. En t = 0.25, slerp
        // avanza 22.5 grados en 4D y nlerp solo atan(0.25 / 0.75), unos 18.4. Es el precio de
        // no usar trigonometria, y la diferencia crece con omega
        // q1 escrito a mano y no con from_axis_angle(Y, 180): este da w = cos(90) = -4e-8, el dot
        // con la identidad sale negativo y el camino corto lo niega, hacia -Y
        const m3d::Quat q0{};
        const m3d::Quat q1{0, 1, 0, 0};
        const m3d::Quat n = m3d::nlerp(q0, q1, 0.25f);
        const m3d::Quat s = m3d::slerp(q0, q1, 0.25f);
        CAPTURE(n.x, n.y, n.z, n.w);
        CAPTURE(s.x, s.y, s.z, s.w);
        REQUIRE_FALSE(nearly_equal(n, s, 1e-3f, 1e-3f));
        // Pero recorre el mismo arco: mismo eje, solo cambia cuanto ha avanzado
        REQUIRE(m3d::nearly_equal(n.x, 0.0f));
        REQUIRE(m3d::nearly_equal(n.z, 0.0f));
        REQUIRE(n.y > 0.0f);
        REQUIRE(n.y < s.y);
    }

    SECTION("Camino corto: nlerp(Quat{}, -q1, 0.5) es 45 grados sobre Y, como slerp en (b)")
    {
        const m3d::Vec3 y{0, 1, 0};
        const m3d::Quat q1 = m3d::from_axis_angle(y, m3d::radians(90.0f));
        const m3d::Quat n = m3d::nlerp(m3d::Quat{}, -q1, 0.5f);
        CAPTURE(n.x, n.y, n.z, n.w);
        REQUIRE(nearly_equal(n, m3d::from_axis_angle(y, m3d::radians(45.0f))));
    }

    SECTION("nlerp(q, -q, t) es q y no aborta")
    {
        // Por que normalize no recibe aqui nada de norma casi 0 es la pregunta 3: en debug, si lo
        // recibiera, el assert de normalize pararia el test
        for (const m3d::Quat &q : grid)
        {
            for (const m3d::f32 t : ts)
            {
                const m3d::Quat s = m3d::nlerp(q, -q, t);
                CAPTURE(q.x, q.y, q.z, q.w, t);
                CAPTURE(s.x, s.y, s.z, s.w);
                REQUIRE(is_finite(s));
                REQUIRE(nearly_equal(s, q));
            }
        }
    }
}

TEST_CASE("Interpolate: lerp de Vec2, Vec3 y Vec4", "[interpolate]")
{
    // Anadidos el 30 nov 2026 para dibujar las aristas de examples/ascii_cube (decision del alumno).
    // Los mismos casos que el lerp de Quat: extremos, punto medio y t = 0.25, que pesa tres veces
    // mas el primero y detecta (1-t) y t intercambiados (con t = 0.5 pasaria en verde igualmente)

    SECTION("Vec2: la arista A = (2,1), B = (10,5) del papel")
    {
        constexpr m3d::Vec2 a{2, 1};
        constexpr m3d::Vec2 b{10, 5};

        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.0f), a));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 1.0f), b));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.5f), m3d::Vec2{6, 3}));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.25f), m3d::Vec2{4, 2}));

        // Fuera de [0, 1] extrapola, no recorta: sigue la misma recta mas alla de los extremos
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 1.5f), m3d::Vec2{14, 7}));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, -0.5f), m3d::Vec2{-2, -1}));
    }

    SECTION("Vec3")
    {
        constexpr m3d::Vec3 a{1, 2, 3};
        constexpr m3d::Vec3 b{5, -6, 7};

        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.0f), a));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 1.0f), b));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.5f), m3d::Vec3{3, -2, 5}));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.25f), m3d::Vec3{2, 0, 4}));
    }

    SECTION("Vec4: los mismos datos que el lerp de Quat, asi los resultados se pueden cotejar")
    {
        constexpr m3d::Vec4 a{1, 2, 3, 4};
        constexpr m3d::Vec4 b{5, -6, 7, -8};

        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.0f), a));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 1.0f), b));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.5f), m3d::Vec4{3, -2, 5, -2}));
        STATIC_REQUIRE(nearly_equal(m3d::lerp(a, b, 0.25f), m3d::Vec4{2, 0, 4, 1}));
    }
}
