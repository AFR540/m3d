#include <catch2/catch_test_macros.hpp>
#include <m3d/mat4.hpp>
#include <m3d/quat.hpp>

namespace
{
    // x² + y² + z² + w², calculado en el test porque Quat aun no tiene length
    constexpr m3d::f32 norm_squared(const m3d::Quat &q)
    {
        return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    }

    constexpr m3d::Vec3 rotate_sandwich(const m3d::Quat &q, const m3d::Vec3 &v)
    {
        const m3d::Quat p{v.x, v.y, v.z, 0.0f};
        const m3d::Quat r{q * p * conjugate(q)};
        return {r.x, r.y, r.z};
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

TEST_CASE("Quat: dot y division por escalar", "[quat]")
{
    STATIC_REQUIRE(m3d::dot(m3d::Quat{1, 2, 3, 4}, m3d::Quat{5, 6, 7, 8}) == 70.0f);
    STATIC_REQUIRE(nearly_equal(m3d::Quat{2, 4, 6, 8} / 2.0f, m3d::Quat{1, 2, 3, 4}));

    m3d::Quat q{2, 4, 6, 8};
    q /= 2.0f;
    REQUIRE(nearly_equal(q, m3d::Quat{1, 2, 3, 4}));
}

// Quat es un cuaternion general, como en GLM (decision del 12 nov 2026): suma, resta, negacion y
// producto por escalar son publicos. Los datos llevan las cuatro componentes distintas para que
// un cruce de componentes (x con w, por ejemplo) no pase en verde.
TEST_CASE("Quat: suma, resta, negacion y producto por escalar", "[quat]")
{
    SECTION("Valores contra papel: los operadores libres operan componente a componente")
    {
        STATIC_REQUIRE(nearly_equal(m3d::Quat{1, 2, 3, 4} + m3d::Quat{5, 6, 7, 8}, m3d::Quat{6, 8, 10, 12}));
        // La resta no es conmutativa: con a - b escrito como b - a saldria {-4, -5, -6, -7}
        STATIC_REQUIRE(nearly_equal(m3d::Quat{5, 7, 9, 11} - m3d::Quat{1, 2, 3, 4}, m3d::Quat{4, 5, 6, 7}));
        // Signos alternos para que un "-" unario que olvide alguna componente se note
        STATIC_REQUIRE(nearly_equal(-m3d::Quat{1, -2, 3, -4}, m3d::Quat{-1, 2, -3, 4}));
        STATIC_REQUIRE(nearly_equal(m3d::Quat{1, 2, 3, 4} * 2.0f, m3d::Quat{2, 4, 6, 8}));
    }

    SECTION("El escalar conmuta: q * s == s * q, tambien con un literal int")
    {
        constexpr m3d::Quat q{1, 2, 3, 4};
        STATIC_REQUIRE(nearly_equal(q * 3.0f, 3.0f * q));
        // Compila y da lo mismo con un int: la pregunta de por que no acaba en Hamilton es tuya
        STATIC_REQUIRE(nearly_equal(2 * q, m3d::Quat{2, 4, 6, 8}));
    }

    SECTION("Los compuestos modifican el objeto y devuelven una referencia a el")
    {
        m3d::Quat q{1, 2, 3, 4};
        q += m3d::Quat{1, 1, 1, 1};
        REQUIRE(nearly_equal(q, m3d::Quat{2, 3, 4, 5}));
        q -= m3d::Quat{2, 2, 2, 2};
        REQUIRE(nearly_equal(q, m3d::Quat{0, 1, 2, 3}));
        // Encadenar solo funciona si *= devuelve Quat&: con Quat por valor, el segundo *= actuaria
        // sobre una copia temporal y q se quedaria multiplicado solo por 3
        (q *= 3.0f) *= 2.0f;
        REQUIRE(nearly_equal(q, m3d::Quat{0, 6, 12, 18}));
    }

    SECTION("Los dos operator* son coherentes: escalar s == Hamilton por el cuaternion real (0,0,0,s)")
    {
        // Un real s es el cuaternion con parte vectorial nula, y el producto de Hamilton por el
        // escala las cuatro componentes. Ata el operator* nuevo al que ya existia
        constexpr m3d::Quat q{1, 2, 3, 4};
        STATIC_REQUIRE(nearly_equal(q * 2.5f, q * m3d::Quat{0, 0, 0, 2.5f}));
        STATIC_REQUIRE(nearly_equal(2.5f * q, m3d::Quat{0, 0, 0, 2.5f} * q));
    }

    SECTION("Hamilton distribuye sobre la suma: (a + b) * c == a * c + b * c")
    {
        // Comprueba que + es la suma del algebra de cuaterniones y no otra cosa. Con ejes no
        // paralelos para que el producto vectorial de Hamilton intervenga
        constexpr m3d::Quat a{1, 2, 3, 4};
        constexpr m3d::Quat b{-2, 0.5f, 1, 3};
        constexpr m3d::Quat c{0.25f, -1, 2, -0.5f};
        STATIC_REQUIRE(nearly_equal((a + b) * c, a * c + b * c));
        STATIC_REQUIRE(nearly_equal(c * (a + b), c * a + c * b));
    }

    SECTION("La suma de dos rotaciones no es una rotacion")
    {
        // Documenta por que estos operadores no son operaciones sobre rotaciones: la identidad mas
        // la identidad da (0,0,0,2), de norma 2. Hay que normalizar para volver a una rotacion
        constexpr m3d::Quat s = m3d::Quat{} + m3d::Quat{};
        STATIC_REQUIRE(norm_squared(s) == 4.0f);
    }

    SECTION("Doble recubrimiento: -q es la misma rotacion que q, pero otro cuaternion")
    {
        // Lo que va a usar el camino corto de slerp. Comparar componentes dice que son distintos;
        // comparar lo que hacen (rotate sobre la base, o to_mat4) dice que son el mismo giro
        const m3d::Quat q = m3d::from_axis_angle(m3d::normalize(m3d::Vec3{1, 2, 3}), m3d::radians(70.0f));
        REQUIRE_FALSE(nearly_equal(q, -q));
        REQUIRE(nearly_equal(m3d::rotate(-q, {1, 0, 0}), m3d::rotate(q, {1, 0, 0})));
        REQUIRE(nearly_equal(m3d::rotate(-q, {0, 1, 0}), m3d::rotate(q, {0, 1, 0})));
        REQUIRE(nearly_equal(m3d::rotate(-q, {0, 0, 1}), m3d::rotate(q, {0, 0, 1})));
        REQUIRE(nearly_equal(m3d::to_mat4(-q), m3d::to_mat4(q)));
    }
}

TEST_CASE("Quat: conjugate", "[quat]")
{
    SECTION("Niega x, y, z y mantiene w")
    {
        STATIC_REQUIRE(nearly_equal(m3d::conjugate(m3d::Quat{1, 2, 3, 4}), m3d::Quat{-1, -2, -3, 4}));
    }

    SECTION("Es el giro con angulo opuesto")
    {
        const m3d::Vec3 n = m3d::normalize(m3d::Vec3{1, 2, 3});
        const m3d::f32 angle = m3d::radians(70.0f);

        REQUIRE(nearly_equal(m3d::conjugate(m3d::from_axis_angle(n, angle)), m3d::from_axis_angle(n, -angle)));
    }
}

TEST_CASE("Quat: inverse", "[quat]")
{
    SECTION("Valores contra papel")
    {
        STATIC_REQUIRE(nearly_equal(m3d::inverse(m3d::Quat{1, 0, 0, 1}), m3d::Quat{-0.5f, 0, 0, 0.5f}));
        REQUIRE(nearly_equal(m3d::inverse(m3d::Quat{1, 2, 3, 4}),
                             m3d::Quat{-1.0f / 30.0f, -2.0f / 30.0f, -3.0f / 30.0f, 4.0f / 30.0f}));
    }

    SECTION("q * inverse(q) es la identidad por los dos lados")
    {
        const m3d::Quat unit = m3d::from_axis_angle(m3d::normalize(m3d::Vec3{1, 2, 3}), m3d::radians(30.0f));

        for (const m3d::Quat &q : {unit, m3d::Quat{1, 0, 0, 1}, m3d::Quat{1, 2, 3, 4}, m3d::Quat{-0.5f, 2, 0.25f, 3}})
        {
            REQUIRE(nearly_equal(q * m3d::inverse(q), m3d::Quat{}));
            REQUIRE(nearly_equal(m3d::inverse(q) * q, m3d::Quat{}));
        }
    }
}

TEST_CASE("Quat: normalize", "[quat]")
{
    SECTION("Valores contra papel")
    {
        REQUIRE(nearly_equal(m3d::normalize(m3d::Quat{0, 0, 0, 2}), m3d::Quat{}));

        const m3d::f32 l = std::sqrt(30.0f);
        REQUIRE(nearly_equal(m3d::normalize(m3d::Quat{1, 2, 3, 4}), m3d::Quat{1.0f / l, 2.0f / l, 3.0f / l, 4.0f / l}));
    }

    SECTION("El resultado tiene norma 1")
    {
        for (const m3d::Quat &q : {m3d::Quat{1, 0, 0, 1}, m3d::Quat{1, 2, 3, 4}, m3d::Quat{-0.5f, 2, 0.25f, 3}})
        {
            REQUIRE(m3d::nearly_equal(norm_squared(m3d::normalize(q)), 1.0f));
        }
    }

    SECTION("Un quaternion ya unitario no cambia")
    {
        const m3d::Quat unit = m3d::from_axis_angle(m3d::normalize(m3d::Vec3{1, 2, 3}), m3d::radians(30.0f));
        REQUIRE(nearly_equal(m3d::normalize(unit), unit));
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

TEST_CASE("Quat: rotate", "[quat]")
{
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    const m3d::f32 angles[] = {m3d::radians(30.0f), m3d::radians(90.0f), m3d::radians(-45.0f),
                               m3d::radians(120.0f), m3d::radians(200.0f), m3d::radians(270.0f)};

    const m3d::Vec3 vectors[] = {
        {1, 0, 0},
        {0, 0, 1},
        {1, 2, 3},
        {-0.5f, 4, 0.25f},
    };

    SECTION("Caso canonico del manual: X girado 90 grados sobre Y da -Z")
    {
        const m3d::Quat q1 = m3d::from_axis_angle({0, 1, 0}, m3d::radians(90.0f));

        REQUIRE(nearly_equal(m3d::rotate(q1, m3d::Vec3{1, 0, 0}), m3d::Vec3{0, 0, -1}));
    }

    SECTION("La identidad no mueve el vector")
    {
        STATIC_REQUIRE(nearly_equal(m3d::rotate(m3d::Quat{}, m3d::Vec3{1, 2, 3}), m3d::Vec3{1, 2, 3}));
    }

    SECTION("Un vector sobre el eje no se mueve")
    {
        const m3d::Vec3 n = m3d::normalize(m3d::Vec3{1, 2, 3});
        const m3d::Vec3 v = n * 2.5f;

        REQUIRE(nearly_equal(m3d::rotate(m3d::from_axis_angle(n, m3d::radians(70.0f)), v), v));
    }

    SECTION("La formula y el sandwich dan el mismo resultado")
    {
        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                const m3d::Quat q = m3d::from_axis_angle(axis, angle);

                for (const m3d::Vec3 &v : vectors)
                {
                    CAPTURE(axis.x, axis.y, axis.z, angle, v.x, v.y, v.z);
                    REQUIRE(nearly_equal(m3d::rotate(q, v), rotate_sandwich(q, v)));
                }
            }
        }
    }

    SECTION("Rotar no cambia la longitud")
    {
        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                const m3d::Quat q = m3d::from_axis_angle(axis, angle);

                for (const m3d::Vec3 &v : vectors)
                {
                    CAPTURE(axis.x, axis.y, axis.z, angle, v.x, v.y, v.z);
                    REQUIRE(m3d::nearly_equal(m3d::length(m3d::rotate(q, v)), m3d::length(v)));
                }
            }
        }
    }
}

TEST_CASE("Quat: to_mat4", "[quat]")
{
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    const m3d::f32 angles[] = {m3d::radians(30.0f), m3d::radians(90.0f), m3d::radians(-45.0f),
                               m3d::radians(120.0f), m3d::radians(200.0f), m3d::radians(270.0f)};

    const m3d::Vec3 vectors[] = {
        {1, 0, 0},
        {0, 0, 1},
        {1, 2, 3},
        {-0.5f, 4, 0.25f},
    };

    // Trampa de to_mat4: colocar las imagenes de los ejes por filas da la traspuesta, que es la
    // rotacion inversa. Cada seccion dice si veria ese error o seria ciega a el

    SECTION("Valores contra papel: 90 grados sobre Y")
    {
        // Prediccion escrita antes de ejecutar: Y no se mueve, X acaba en -Z y Z acaba en +X.
        // Ve la traspuesta: la matriz no es simetrica
        const m3d::Mat4 expected{{0, 0, -1, 0}, {0, 1, 0, 0}, {1, 0, 0, 0}, {0, 0, 0, 1}};

        REQUIRE(nearly_equal(m3d::to_mat4(m3d::from_axis_angle({0, 1, 0}, m3d::radians(90.0f))), expected));
    }

    SECTION("La identidad da la matriz identidad")
    {
        // Ciega a la traspuesta: la identidad es su propia traspuesta
        REQUIRE(nearly_equal(m3d::to_mat4(m3d::Quat{}), m3d::identity()));

        // to_mat4 es constexpr: se puede evaluar en compilacion
        STATIC_REQUIRE(nearly_equal(m3d::to_mat4(m3d::Quat{}), m3d::identity()));
    }

    SECTION("Composicion del manual: to_mat4(q1 * q2) == to_mat4(q1) * to_mat4(q2)")
    {
        // Ve la traspuesta porque los ejes no son paralelos: trasponer invierte el orden
        // del producto, (A * B)^t == B^t * A^t, y estos dos giros no conmutan
        const m3d::Quat q1 = m3d::from_axis_angle({0, 1, 0}, m3d::radians(90.0f));
        const m3d::Quat q2 = m3d::from_axis_angle({1, 0, 0}, m3d::radians(90.0f));

        REQUIRE(nearly_equal(m3d::to_mat4(q1 * q2), m3d::to_mat4(q1) * m3d::to_mat4(q2)));
        REQUIRE(nearly_equal(m3d::to_mat4(q2 * q1), m3d::to_mat4(q2) * m3d::to_mat4(q1)));
    }

    SECTION("La composicion se cumple con cualquier par de ejes")
    {
        // Los pares que repiten eje son ciegos a la traspuesta: dos giros sobre el mismo eje
        // conmutan. Los pares con ejes distintos la ven
        for (const m3d::Vec3 &axis_a : axes)
        {
            for (const m3d::Vec3 &axis_b : axes)
            {
                const m3d::Quat a = m3d::from_axis_angle(axis_a, m3d::radians(70.0f));
                const m3d::Quat b = m3d::from_axis_angle(axis_b, m3d::radians(-110.0f));

                CAPTURE(axis_a.x, axis_a.y, axis_a.z, axis_b.x, axis_b.y, axis_b.z);
                REQUIRE(nearly_equal(m3d::to_mat4(a * b), m3d::to_mat4(a) * m3d::to_mat4(b)));
            }
        }
    }

    SECTION("La matriz hace lo mismo que rotate, con direcciones y con puntos")
    {
        // Ve la traspuesta, salvo cuando el vector esta sobre el eje de giro: ahi ni la
        // rotacion ni su inversa lo mueven
        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                const m3d::Quat q = m3d::from_axis_angle(axis, angle);
                const m3d::Mat4 m = m3d::to_mat4(q);

                for (const m3d::Vec3 &v : vectors)
                {
                    const m3d::Vec3 rotated = m3d::rotate(q, v);

                    CAPTURE(axis.x, axis.y, axis.z, angle, v.x, v.y, v.z);
                    REQUIRE(nearly_equal(m * m3d::Vec4{v, 0.0f}, m3d::Vec4{rotated, 0.0f}));
                    REQUIRE(nearly_equal(m * m3d::Vec4{v, 1.0f}, m3d::Vec4{rotated, 1.0f}));
                }
            }
        }
    }

    SECTION("Un giro sobre un eje coordenado coincide con rotate_x, rotate_y y rotate_z")
    {
        // Ve la traspuesta: ningun angulo de la lista es 0 ni 180 grados
        for (const m3d::f32 angle : angles)
        {
            CAPTURE(angle);
            REQUIRE(nearly_equal(m3d::to_mat4(m3d::from_axis_angle({1, 0, 0}, angle)), m3d::rotate_x(angle)));
            REQUIRE(nearly_equal(m3d::to_mat4(m3d::from_axis_angle({0, 1, 0}, angle)), m3d::rotate_y(angle)));
            REQUIRE(nearly_equal(m3d::to_mat4(m3d::from_axis_angle({0, 0, 1}, angle)), m3d::rotate_z(angle)));
        }
    }

    SECTION("El conjugado da la matriz traspuesta")
    {
        // Ciega a la traspuesta: el error traspone los dos lados de la igualdad a la vez
        for (const m3d::Vec3 &axis : axes)
        {
            for (const m3d::f32 angle : angles)
            {
                const m3d::Quat q = m3d::from_axis_angle(axis, angle);

                CAPTURE(axis.x, axis.y, axis.z, angle);
                REQUIRE(nearly_equal(m3d::to_mat4(m3d::conjugate(q)), m3d::transpose(m3d::to_mat4(q))));
            }
        }
    }
}
