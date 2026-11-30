#include <catch2/catch_test_macros.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <m3d/vec2.hpp>
#include <m3d/vec3.hpp>
#include <m3d/vec4.hpp>
#include <m3d/mat4.hpp>
#include <m3d/quat.hpp>
#include <m3d/interpolate.hpp>

namespace
{
    constexpr m3d::Vec3 to_m3d(const glm::vec3 &glmV)
    {
        return m3d::Vec3{glmV.x, glmV.y, glmV.z};
    }

    constexpr glm::vec3 to_glm(const m3d::Vec3 &m3dV)
    {
        return glm::vec3{m3dV.x, m3dV.y, m3dV.z};
    }

    constexpr m3d::Vec4 to_m3d(const glm::vec4 &glmV)
    {
        return m3d::Vec4{glmV.x, glmV.y, glmV.z, glmV.w};
    }

    constexpr glm::vec4 to_glm(const m3d::Vec4 &m3dV)
    {
        return glm::vec4{m3dV.x, m3dV.y, m3dV.z, m3dV.w};
    }

    constexpr m3d::Mat4 to_m3d(const glm::mat4 &glmM)
    {
        return m3d::Mat4{to_m3d(glmM[0]), to_m3d(glmM[1]), to_m3d(glmM[2]), to_m3d(glmM[3])};
    }

    constexpr glm::mat4 to_glm(const m3d::Mat4 &m3dM)
    {
        return glm::mat4{to_glm(m3dM.cols[0]), to_glm(m3dM.cols[1]), to_glm(m3dM.cols[2]), to_glm(m3dM.cols[3])};
    }

    // Quaternions: se copia siempre por nombre de componente, nunca por indice ni por el
    // constructor de cuatro escalares de GLM, que recibe la w primero
    constexpr m3d::Quat to_m3d(const glm::quat &glmQ)
    {
        return m3d::Quat{glmQ.x, glmQ.y, glmQ.z, glmQ.w};
    }

    constexpr glm::quat to_glm(const m3d::Quat &m3dQ)
    {
        return glm::quat::wxyz(m3dQ.w, m3dQ.x, m3dQ.y, m3dQ.z);
    }
}

TEST_CASE("GLM: comparacion LookAt", "[vs_glm]")
{
    struct Camera
    {
        m3d::Vec3 eye, center, up;
    };
    // Los casos triviales y los dos sin simetrias de test_mat4, mas up no unitario y una camara cualquiera
    const Camera cameras[] = {
        {{0, 0, 5}, {0, 0, 0}, {0, 1, 0}},
        {{5, 0, 0}, {0, 0, 0}, {0, 1, 0}},
        {{4, 0, 3}, {0, 0, 0}, {0, 1, 0}},
        {{1, 2, 3}, {4, -1, 0}, {0, 1, 0}},
        {{1, 2, 3}, {4, -1, 0}, {0, 5, 0}},
        {{-2, 3, -1}, {1, 0, 2}, {1, 1, 0}},
    };

    for (const Camera &c : cameras)
    {
        const m3d::Mat4 expected = to_m3d(glm::lookAt(to_glm(c.eye), to_glm(c.center), to_glm(c.up)));

        REQUIRE(nearly_equal(m3d::look_at(c.eye, c.center, c.up), expected));
    }
}

TEST_CASE("GLM: comparacion perspective", "[vs_glm]")
{
    struct Perspective
    {
        m3d::f32 fov_y, aspect, z_near, z_far;
    };

    const Perspective pData[] = {
        {m3d::radians(90.0f), 2.0f, 1.0f, 100.0f},
        {m3d::radians(40.0f), 1.5f, 1.0f, 60.0f},
        {m3d::radians(120.0f), 3.0f, 2.0f, 10.0f},
        {m3d::radians(90.0f), 3.0f, 1.0f, 100.0f},
        {m3d::radians(90.0f), 1.0f, 1.0f, 50.0f},
        {m3d::radians(20.0f), 3.5f, 10.0f, 30.0f},
        {m3d::radians(90.0f), 0.3f, 10.0f, 30.0f},
        {m3d::radians(20.0f), 0.5f, 10.0f, 30.0f},
        {m3d::radians(130.0f), 0.9f, 100.0f, 101.0f},
    };

    const m3d::Vec4 points[] = {
        {2.0f, 3.0f, -1.0f, 1.0f},
        {1.0f, 1.0f, -1.0f, 1.0f},
        {2.6f, 5.0f, -3.0f, 1.0f},
        {4.0f, 6.0f, -2.0f, 1.0f},
        {6.0f, 9.0f, -3.0f, 1.0f},
        {2.0f, 1.0f, -12.0f, 1.0f},
    };

    for (const Perspective &perspective : pData)
    {
        const m3d::Mat4 pers_m3d = m3d::perspective(perspective.fov_y, perspective.aspect, perspective.z_near, perspective.z_far);
        const glm::mat4 pers_glm = glm::perspective(perspective.fov_y, perspective.aspect, perspective.z_near, perspective.z_far);
        REQUIRE(nearly_equal(pers_m3d, to_m3d(pers_glm)));
        for (const m3d::Vec4 &point : points)
        {
            const glm::vec4 point_glm = to_glm(point);

            const m3d::Vec4 p_prima_m3d = pers_m3d * point;
            const glm::vec4 p_prima_glm = pers_glm * point_glm;

            REQUIRE(nearly_equal(p_prima_m3d, to_m3d(p_prima_glm)));
        }
    }
}

TEST_CASE("GLM: comparacion orthographic", "[vs_glm]")
{
    struct OrthoData
    {
        const m3d::f32 left, right, bottom, top, z_near, z_far;
    };

    const OrthoData data[] = {
        {1.0f, 10.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {3.0f, 10.0f, 14.0f, 30.f, 1.0f, 50.0f},
        {21.0f, 50.0f, 121.0f, 60.f, 1.0f, 50.0f},
        {10.0f, 20.0f, 11.0f, 60.f, 200.0f, 250.0f},
        {12.4f, 15.0f, 1.0f, 60.f, 1.0f, 10.0f},
        {53.2f, 10.0f, 1.0f, 2.f, 10.0f, 100.0f},
        {4.0f, 10.0f, 5.0f, 10.f, 10.0f, 20.0f},
        {100.0f, 200.0f, 6.0f, 10.f, 5.0f, 10.0f},
        {12.0f, 10.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {12.0f, 1.0f, 1.0f, 10.f, 1.0f, 100.0f},
        {-10.0f, 10.0f, -5.0f, 5.0f, 1.0f, 100.0f},
        {-4.0f, 4.0f, -3.0f, 3.0f, 0.0f, 50.0f},
        {-4.0f, 4.0f, -3.0f, 3.0f, -20.0f, 20.0f}};

    for (const OrthoData &d : data)
    {
        const m3d::Mat4 ortho_m3d = m3d::orthographic(d.left, d.right, d.bottom, d.top, d.z_near, d.z_far);
        const glm::mat4 ortho_glm = glm::ortho(d.left, d.right, d.bottom, d.top, d.z_near, d.z_far);

        REQUIRE(nearly_equal(ortho_m3d, to_m3d(ortho_glm)));
    }
}

TEST_CASE("GLM: comparacion from_axis_angle", "[vs_glm]")
{
    // Ejes unitarios: from_axis_angle lo exige con assert y glm::angleAxis no normaliza
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    const m3d::f32 angles[] = {0.0f, m3d::radians(90.0f), m3d::radians(180.0f), m3d::radians(-45.0f),
                               m3d::radians(270.0f)};

    for (const m3d::Vec3 &axis : axes)
    {
        for (const m3d::f32 angle : angles)
        {
            const m3d::Quat q_m3d = m3d::from_axis_angle(axis, angle);
            // angleAxis recibe el angulo primero, al reves que from_axis_angle
            const m3d::Quat q_glm = to_m3d(glm::angleAxis(angle, to_glm(axis)));

            CAPTURE(axis.x, axis.y, axis.z, angle);
            CAPTURE(q_m3d.x, q_m3d.y, q_m3d.z, q_m3d.w);
            CAPTURE(q_glm.x, q_glm.y, q_glm.z, q_glm.w);
            REQUIRE(nearly_equal(q_m3d, q_glm));
        }
    }
}

TEST_CASE("GLM: comparacion producto de quaternions", "[vs_glm]")
{
    struct Rotation
    {
        m3d::Vec3 axis;
        m3d::f32 angle;
    };

    struct Pair
    {
        Rotation a, b;
    };

    // Ejes no paralelos salvo el ultimo caso: con ejes paralelos el cross de las partes
    // vectoriales es cero y un error en ese termino pasaria desapercibido
    const Pair pairs[] = {
        {{{0, 1, 0}, m3d::radians(90.0f)}, {{1, 0, 0}, m3d::radians(90.0f)}}, // q1*q2 del manual
        {{{1, 0, 0}, m3d::radians(90.0f)}, {{0, 1, 0}, m3d::radians(90.0f)}}, // el mismo par en orden inverso
        {{m3d::normalize(m3d::Vec3{1, 2, 3}), m3d::radians(30.0f)}, {m3d::normalize(m3d::Vec3{-2, 1, 0.5f}), m3d::radians(120.0f)}},
        {{{0, 0, 1}, m3d::radians(-60.0f)}, {m3d::normalize(m3d::Vec3{1, 1, 0}), m3d::radians(200.0f)}},
        {{{0, 0, 1}, m3d::radians(40.0f)}, {{0, 0, 1}, m3d::radians(70.0f)}},
    };

    for (const Pair &p : pairs)
    {
        // Las dos entradas se construyen con from_axis_angle y se pasan a GLM tal cual,
        // asi este test solo depende de operator*
        const m3d::Quat a = m3d::from_axis_angle(p.a.axis, p.a.angle);
        const m3d::Quat b = m3d::from_axis_angle(p.b.axis, p.b.angle);

        const m3d::Quat ab_m3d = a * b;
        const m3d::Quat ab_glm = to_m3d(to_glm(a) * to_glm(b));

        CAPTURE(a.x, a.y, a.z, a.w);
        CAPTURE(b.x, b.y, b.z, b.w);
        CAPTURE(ab_m3d.x, ab_m3d.y, ab_m3d.z, ab_m3d.w);
        CAPTURE(ab_glm.x, ab_glm.y, ab_glm.z, ab_glm.w);
        REQUIRE(nearly_equal(ab_m3d, ab_glm));
    }
}

TEST_CASE("GLM: comparacion rotate", "[vs_glm]")
{
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    // 0 y 180 grados anulan terminos de la formula: estan en la lista, pero no son los unicos
    const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(90.0f), m3d::radians(-45.0f),
                               m3d::radians(120.0f), m3d::radians(180.0f), m3d::radians(200.0f),
                               m3d::radians(270.0f)};

    // Vectores no paralelos a la mayoria de los ejes: un vector sobre el eje anula los dos cross
    const m3d::Vec3 vectors[] = {
        {1, 0, 0},
        {0, 0, 1},
        {1, 2, 3},
        {-0.5f, 4, 0.25f},
    };

    for (const m3d::Vec3 &axis : axes)
    {
        for (const m3d::f32 angle : angles)
        {
            const m3d::Quat q = m3d::from_axis_angle(axis, angle);
            const glm::quat q_glm = glm::angleAxis(angle, to_glm(axis));

            for (const m3d::Vec3 &v : vectors)
            {
                const m3d::Vec3 rotated_m3d = m3d::rotate(q, v);
                const m3d::Vec3 rotated_glm = to_m3d(q_glm * to_glm(v));

                CAPTURE(axis.x, axis.y, axis.z, angle, v.x, v.y, v.z);
                CAPTURE(rotated_m3d.x, rotated_m3d.y, rotated_m3d.z);
                CAPTURE(rotated_glm.x, rotated_glm.y, rotated_glm.z);
                REQUIRE(nearly_equal(rotated_m3d, rotated_glm));
            }
        }
    }
}

TEST_CASE("GLM: comparacion to_mat4", "[vs_glm]")
{
    const m3d::Vec3 axes[] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    // 0 y 180 grados son ciegos a una to_mat4 traspuesta: la matriz de esos giros es igual a
    // su traspuesta. Estan en la lista, pero no son los unicos
    const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(90.0f), m3d::radians(-45.0f),
                               m3d::radians(120.0f), m3d::radians(180.0f), m3d::radians(200.0f),
                               m3d::radians(270.0f)};

    for (const m3d::Vec3 &axis : axes)
    {
        for (const m3d::f32 angle : angles)
        {
            // El mismo quaternion para los dos, pasado a GLM por nombre de componente:
            // asi este test solo depende de to_mat4
            const m3d::Quat q = m3d::from_axis_angle(axis, angle);

            const m3d::Mat4 m_m3d = m3d::to_mat4(q);
            const m3d::Mat4 m_glm = to_m3d(glm::mat4_cast(to_glm(q)));

            CAPTURE(axis.x, axis.y, axis.z, angle);
            REQUIRE(nearly_equal(m_m3d, m_glm));
        }
    }
}

TEST_CASE("GLM: comparacion slerp", "[vs_glm]")
{
    // glm::slerp de tres argumentos coge el camino corto, como el nuestro. glm::mix NO lo coge:
    // compararse con mix daria fallos en los pares con dot < 0 aunque slerp estuviera bien
    const m3d::Vec3 axes[] = {
        {0, 1, 0},
        m3d::normalize(m3d::Vec3{1, 2, 3}),
        m3d::normalize(m3d::Vec3{-2, 1, 0.5f}),
    };

    // 200 y 270 grados dan w < 0: emparejados con los demas producen dot < 0
    const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(90.0f),
                               m3d::radians(-45.0f), m3d::radians(200.0f), m3d::radians(270.0f)};

    const m3d::f32 ts[] = {0.0f, 0.25f, 0.37f, 0.5f, 0.75f, 1.0f};

    for (const m3d::Vec3 &axis0 : axes)
    {
        for (const m3d::f32 angle0 : angles)
        {
            for (const m3d::Vec3 &axis1 : axes)
            {
                for (const m3d::f32 angle1 : angles)
                {
                    // Los mismos cuaterniones para los dos, pasados a GLM por nombre de componente:
                    // asi este test solo depende de slerp
                    const m3d::Quat q0 = m3d::from_axis_angle(axis0, angle0);
                    const m3d::Quat q1 = m3d::from_axis_angle(axis1, angle1);

                    // Con dot ~ 0 las dos rotaciones estan a 180 grados: los dos caminos miden lo
                    // mismo y el que se coge depende del signo del redondeo del dot. GLM suma los
                    // cuatro productos en otro orden que m3d, asi que ahi pueden ir cada uno por
                    // un lado sin que ninguno este mal (p. ej. 90 y 270 grados sobre el mismo eje)
                    if (m3d::absolute(m3d::dot(q0, q1)) < 1e-5f)
                    {
                        continue;
                    }

                    for (const m3d::f32 t : ts)
                    {
                        const m3d::Quat s_m3d = m3d::slerp(q0, q1, t);
                        const m3d::Quat s_glm = to_m3d(glm::slerp(to_glm(q0), to_glm(q1), t));

                        CAPTURE(q0.x, q0.y, q0.z, q0.w);
                        CAPTURE(q1.x, q1.y, q1.z, q1.w);
                        CAPTURE(t);
                        CAPTURE(s_m3d.x, s_m3d.y, s_m3d.z, s_m3d.w);
                        CAPTURE(s_glm.x, s_glm.y, s_glm.z, s_glm.w);
                        REQUIRE(nearly_equal(s_m3d, s_glm));
                    }
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Hito H04: operaciones de Mat4 y producto MVP contra GLM.
// Que se compara y las predicciones en papel son del alumno (30 nov 2026). Las referencias
// de GLM se construyen con la identidad, glm::mat4{1.0f}, salvo donde se dice lo contrario
// ---------------------------------------------------------------------------

namespace
{
    // Matrices generales, sin simetrias ni ceros que ayuden: con ellas, confundir filas con
    // columnas o a * b con b * a cambia el resultado. Las dos primeras son la M y la N de
    // test_mat4.cpp. Las tres son invertibles: determinantes -10, -56 y 31.234375
    constexpr m3d::Mat4 kGeneral[] = {
        {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}},
        {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}},
        {{0.5f, -2, 3, 1}, {4, 0.25f, -1, 2}, {-3, 1, 2, 0.5f}, {1, 2, -0.75f, 3}},
    };

    // Una matriz de modelo tipica: escala, despues gira en x, despues en y, y por ultimo
    // traslada. Con vectores columna se lee de derecha a izquierda
    inline m3d::Mat4 trs(const m3d::Vec3 &t, m3d::f32 yaw, m3d::f32 pitch, const m3d::Vec3 &s)
    {
        return m3d::translate(t) * m3d::rotate_y(yaw) * m3d::rotate_x(pitch) * m3d::scale(s);
    }
}

TEST_CASE("GLM: comparacion translate", "[vs_glm]")
{
    // Componentes negativas, decimales y nulas. Si la traslacion fuera a la ultima fila en vez
    // de a la ultima columna, todos los casos menos el primero lo detectarian
    const m3d::Vec3 offsets[] = {{0, 0, 0}, {1, 2, 3}, {-4.5f, 0.25f, 7}, {0, -2, 0}};

    for (const m3d::Vec3 &t : offsets)
    {
        // Con la identidad, m * T y T * m son lo mismo: este test no depende de la prediccion a)
        const m3d::Mat4 expected = to_m3d(glm::translate(glm::mat4{1.0f}, to_glm(t)));

        CAPTURE(t.x, t.y, t.z);
        REQUIRE(nearly_equal(m3d::translate(t), expected));
    }
}

TEST_CASE("GLM: comparacion scale", "[vs_glm]")
{
    // Escala uniforme, no uniforme, una reflexion (componente negativa) y decimales
    const m3d::Vec3 factors[] = {{1, 1, 1}, {2, 2, 2}, {2, 3, 4}, {-1, 1, 1}, {0.5f, -2, 10}};

    for (const m3d::Vec3 &s : factors)
    {
        const m3d::Mat4 expected = to_m3d(glm::scale(glm::mat4{1.0f}, to_glm(s)));

        CAPTURE(s.x, s.y, s.z);
        REQUIRE(nearly_equal(m3d::scale(s), expected));
    }
}

TEST_CASE("GLM: comparacion rotate_x, rotate_y y rotate_z", "[vs_glm]")
{
    // GLM no tiene rotate_x: su equivalente es glm::rotate con el eje de coordenadas.
    // Se guarda un puntero a cada funcion de m3d para recorrer los tres ejes con el mismo bucle
    struct AxisRotation
    {
        const char *name;
        m3d::Mat4 (*rotate_m3d)(m3d::f32);
        glm::vec3 axis;
    };

    const AxisRotation rotations[] = {
        {"rotate_x", m3d::rotate_x, {1, 0, 0}},
        {"rotate_y", m3d::rotate_y, {0, 1, 0}},
        {"rotate_z", m3d::rotate_z, {0, 0, 1}},
    };

    // Prediccion d): 0 y 180 grados no detectan un signo cambiado en el sin, porque ahi
    // sin = 0. Estan en la lista, pero no solos. 45 y 75 los propuso el alumno
    const m3d::f32 angles[] = {0.0f, m3d::radians(30.0f), m3d::radians(45.0f), m3d::radians(75.0f),
                               m3d::radians(90.0f), m3d::radians(-45.0f), m3d::radians(120.0f),
                               m3d::radians(180.0f), m3d::radians(200.0f), m3d::radians(270.0f)};

    for (const AxisRotation &r : rotations)
    {
        for (const m3d::f32 angle : angles)
        {
            const m3d::Mat4 expected = to_m3d(glm::rotate(glm::mat4{1.0f}, angle, r.axis));

            CAPTURE(r.name, angle);
            REQUIRE(nearly_equal(r.rotate_m3d(angle), expected));
        }
    }
}

TEST_CASE("GLM: glm::translate, glm::rotate y glm::scale multiplican por la derecha", "[vs_glm]")
{
    // Prediccion a) del alumno: glm::translate(m, v) devuelve m * T(v), no T(v) * m.
    // Con m = identidad no se puede distinguir, asi que aqui m es una matriz general.
    // El REQUIRE_FALSE comprueba que el test distingue los dos ordenes de verdad: si para esta
    // m diera lo mismo m * T que T * m, el REQUIRE pasaria fuese cual fuese la respuesta.
    // Importa para el test del MVP de abajo, que construye el modelo de GLM a la manera de
    // LearnOpenGL: model = glm::translate(model, ...), model = glm::rotate(model, ...)
    const m3d::Vec3 t{1, 2, 3};
    const m3d::Vec3 s{2, -1, 0.5f};
    const m3d::f32 angle = m3d::radians(75.0f);

    for (const m3d::Mat4 &m : kGeneral)
    {
        const glm::mat4 m_glm = to_glm(m);

        const m3d::Mat4 T = m3d::translate(t);
        const m3d::Mat4 translated_glm = to_m3d(glm::translate(m_glm, to_glm(t)));
        REQUIRE(nearly_equal(translated_glm, m * T));
        REQUIRE_FALSE(nearly_equal(translated_glm, T * m));

        const m3d::Mat4 R = m3d::rotate_y(angle);
        const m3d::Mat4 rotated_glm = to_m3d(glm::rotate(m_glm, angle, glm::vec3{0, 1, 0}));
        REQUIRE(nearly_equal(rotated_glm, m * R));
        REQUIRE_FALSE(nearly_equal(rotated_glm, R * m));

        const m3d::Mat4 S = m3d::scale(s);
        const m3d::Mat4 scaled_glm = to_m3d(glm::scale(m_glm, to_glm(s)));
        REQUIRE(nearly_equal(scaled_glm, m * S));
        REQUIRE_FALSE(nearly_equal(scaled_glm, S * m));
    }
}

TEST_CASE("GLM: comparacion Mat4 * Mat4", "[vs_glm]")
{
    // Todos los pares, en los dos ordenes y cada matriz consigo misma. Las entradas se pasan a
    // GLM tal cual, asi que este test solo depende del producto
    for (const m3d::Mat4 &a : kGeneral)
    {
        for (const m3d::Mat4 &b : kGeneral)
        {
            const m3d::Mat4 expected = to_m3d(to_glm(a) * to_glm(b));

            CAPTURE(a.cols[0].x, b.cols[0].x);
            REQUIRE(nearly_equal(a * b, expected));
        }
    }
}

TEST_CASE("GLM: comparacion Mat4 * Vec4", "[vs_glm]")
{
    // Un punto (w = 1), una direccion (w = 0), el origen y una w cualquiera.
    // Hasta ahora este producto solo se usaba de pasada en el test de perspective
    const m3d::Vec4 vectors[] = {{1, 2, 3, 1}, {-2, 0.5f, 4, 0}, {0, 0, 0, 1}, {3, -1, 2, 2.5f}};

    for (const m3d::Mat4 &m : kGeneral)
    {
        for (const m3d::Vec4 &v : vectors)
        {
            const m3d::Vec4 expected = to_m3d(to_glm(m) * to_glm(v));

            CAPTURE(m.cols[0].x, v.x, v.y, v.z, v.w);
            REQUIRE(nearly_equal(m * v, expected));
        }
    }
}

TEST_CASE("GLM: comparacion transpose", "[vs_glm]")
{
    // Generales y de modelo: una matriz simetrica no detectaria una transpose que no hace nada
    const m3d::Mat4 matrices[] = {
        kGeneral[0], kGeneral[1], kGeneral[2],
        trs({1, 2, 3}, m3d::radians(30.0f), m3d::radians(75.0f), {2, 1, 0.5f}),
    };

    for (const m3d::Mat4 &m : matrices)
    {
        CAPTURE(m.cols[0].x, m.cols[0].y);
        REQUIRE(nearly_equal(m3d::transpose(m), to_m3d(glm::transpose(to_glm(m)))));
    }
}

TEST_CASE("GLM: comparacion determinant", "[vs_glm]")
{
    // Generales, una de modelo (su determinante es el producto de las escalas: 2 * 1 * 0.5),
    // una reflexion (determinante negativo) y una singular, con dos columnas iguales
    const m3d::Mat4 matrices[] = {
        kGeneral[0], kGeneral[1], kGeneral[2],
        trs({1, 2, 3}, m3d::radians(30.0f), m3d::radians(75.0f), {2, 1, 0.5f}),
        m3d::scale({-1, 1, 1}),
        {{1, 2, 3, 4}, {1, 2, 3, 4}, {0, 1, 0, 2}, {5, 0, 1, 1}},
    };

    for (const m3d::Mat4 &m : matrices)
    {
        const m3d::f32 det_m3d = m3d::determinant(m);
        const m3d::f32 det_glm = glm::determinant(to_glm(m));

        CAPTURE(det_m3d, det_glm);
        REQUIRE(m3d::nearly_equal(det_m3d, det_glm));
    }
}

TEST_CASE("GLM: comparacion inverse", "[vs_glm]")
{
    // M * inverse(M) == I ya esta en test_mat4.cpp (prediccion f): ese prueba la propiedad
    // matematica y este, que los numeros son los de la referencia.
    // Las de modelo tienen escalas grandes y pequenas: la inversa de una escala 0.01 tiene
    // entradas de 100 y una traslacion grande, que es donde la tolerancia se pone a prueba
    const m3d::Mat4 matrices[] = {
        kGeneral[0], kGeneral[1], kGeneral[2],
        trs({1, 2, 3}, m3d::radians(30.0f), m3d::radians(75.0f), {2, 1, 0.5f}),
        trs({-5, 0.5f, 8}, m3d::radians(200.0f), m3d::radians(-45.0f), {100, 100, 100}),
        trs({4, -3, 2}, m3d::radians(120.0f), m3d::radians(45.0f), {0.01f, 0.02f, 0.05f}),
    };

    for (const m3d::Mat4 &m : matrices)
    {
        const m3d::Mat4 expected = to_m3d(glm::inverse(to_glm(m)));

        CAPTURE(m.cols[0].x, m.cols[0].y, m3d::determinant(m));
        REQUIRE(nearly_equal(m3d::inverse(m), expected));
    }
}

TEST_CASE("GLM: comparacion MVP (projection * view * model)", "[vs_glm]")
{
    // El criterio del hito H04. Cada lado construye la cadena entera con sus propias funciones:
    // - m3d: model = trs(...), y despues projection * view * model.
    // - GLM: el model a la manera de LearnOpenGL, partiendo de la identidad y encadenando
    //   translate, rotate, rotate y scale. Si la prediccion a) es correcta (cada llamada
    //   multiplica por la derecha), sale T * Ry * Rx * S, la misma matriz que trs.
    //   Si este test y el de la prediccion a) fallan a la vez, mirar primero ese.
    // Como dijo el alumno en e): esto prueba que m3d y GLM componen igual, no que el orden
    // P * V * M sea el correcto. Eso lo da la convencion de vectores columna
    struct Scene
    {
        m3d::Vec3 position;
        m3d::f32 yaw, pitch;
        m3d::Vec3 size;
        m3d::Vec3 eye, center, up;
        m3d::f32 fov_y, aspect, z_near, z_far;
    };

    const Scene scenes[] = {
        // El cubo del ejemplo ascii_cube: en el origen, girado, camara en +z mirandolo
        {{0, 0, 0}, m3d::radians(30.0f), m3d::radians(20.0f), {1, 1, 1},
         {0, 0, 5}, {0, 0, 0}, {0, 1, 0},
         m3d::radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f},
        // Todo distinto de cero y sin simetrias: escala no uniforme, camara desplazada
        {{2, -1, 3}, m3d::radians(75.0f), m3d::radians(-40.0f), {2, 0.5f, 1.5f},
         {-4, 3, 10}, {1, 0, 2}, {0, 1, 0},
         m3d::radians(45.0f), 4.0f / 3.0f, 1.0f, 50.0f},
        // Angulos grandes y una camara que mira al objeto desde arriba y en diagonal
        {{-3, 2, -6}, m3d::radians(200.0f), m3d::radians(120.0f), {0.5f, 3, 1},
         {6, 5, 4}, {-3, 2, -6}, {0, 1, 0},
         m3d::radians(90.0f), 2.0f, 0.5f, 30.0f},
    };

    // Los 8 vertices de un cubo de lado 2 centrado en el origen, en espacio de modelo
    const m3d::Vec3 vertices[] = {
        {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
        {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1},
    };

    for (const Scene &sc : scenes)
    {
        const m3d::Mat4 model = trs(sc.position, sc.yaw, sc.pitch, sc.size);
        const m3d::Mat4 view = m3d::look_at(sc.eye, sc.center, sc.up);
        const m3d::Mat4 projection = m3d::perspective(sc.fov_y, sc.aspect, sc.z_near, sc.z_far);
        const m3d::Mat4 mvp = projection * view * model;

        glm::mat4 model_glm{1.0f};
        model_glm = glm::translate(model_glm, to_glm(sc.position));
        model_glm = glm::rotate(model_glm, sc.yaw, glm::vec3{0, 1, 0});
        model_glm = glm::rotate(model_glm, sc.pitch, glm::vec3{1, 0, 0});
        model_glm = glm::scale(model_glm, to_glm(sc.size));
        const glm::mat4 view_glm = glm::lookAt(to_glm(sc.eye), to_glm(sc.center), to_glm(sc.up));
        const glm::mat4 projection_glm = glm::perspective(sc.fov_y, sc.aspect, sc.z_near, sc.z_far);
        const glm::mat4 mvp_glm = projection_glm * view_glm * model_glm;

        CAPTURE(sc.position.x, sc.position.y, sc.position.z, sc.eye.x, sc.eye.y, sc.eye.z);

        // La pieza del model por separado primero: si falla el MVP, dice si mirar ahi o despues
        REQUIRE(nearly_equal(model, to_m3d(model_glm)));
        REQUIRE(nearly_equal(mvp, to_m3d(mvp_glm)));

        // Y el camino de cada vertice, el mismo que seguira ascii_cube: espacio de clip y,
        // tras dividir por w, NDC. Todos los vertices estan delante de la camara (w > 0)
        for (const m3d::Vec3 &v : vertices)
        {
            const m3d::Vec4 clip = mvp * m3d::Vec4{v, 1.0f};
            const m3d::Vec4 clip_glm = to_m3d(mvp_glm * glm::vec4{to_glm(v), 1.0f});

            CAPTURE(v.x, v.y, v.z, clip.x, clip.y, clip.z, clip.w);
            REQUIRE(clip.w > 0.0f);
            REQUIRE(nearly_equal(clip, clip_glm));

            const m3d::Vec3 ndc{clip.x / clip.w, clip.y / clip.w, clip.z / clip.w};
            const m3d::Vec3 ndc_glm{clip_glm.x / clip_glm.w, clip_glm.y / clip_glm.w, clip_glm.z / clip_glm.w};
            REQUIRE(nearly_equal(ndc, ndc_glm));
        }
    }
}

TEST_CASE("GLM: comparacion lerp de Vec2, Vec3 y Vec4 (glm::mix)", "[vs_glm]")
{
    // glm::mix es el lerp de GLM. Tampoco recorta t: con t fuera de [0, 1] los dos extrapolan,
    // asi que esos valores entran en la lista. 0.37 es un t sin decimales "redondos"
    const m3d::f32 ts[] = {0.0f, 0.25f, 0.37f, 0.5f, 1.0f, -0.5f, 1.5f};

    struct Pair
    {
        m3d::Vec4 a, b;
    };

    // Para Vec2 y Vec3 se usan las primeras componentes de cada par
    const Pair pairs[] = {
        {{2, 1, 0, 0}, {10, 5, 0, 0}}, // la arista A-B del papel
        {{1, 2, 3, 4}, {5, -6, 7, -8}},
        {{-0.5f, 10, 0, 2}, {3, 3, -4, 0.25f}},
    };

    for (const Pair &p : pairs)
    {
        for (const m3d::f32 t : ts)
        {
            CAPTURE(p.a.x, p.a.y, p.a.z, p.a.w, p.b.x, p.b.y, p.b.z, p.b.w, t);

            const m3d::Vec2 a2{p.a.x, p.a.y};
            const m3d::Vec2 b2{p.b.x, p.b.y};
            const glm::vec2 mix2 = glm::mix(glm::vec2{a2.x, a2.y}, glm::vec2{b2.x, b2.y}, t);
            REQUIRE(nearly_equal(m3d::lerp(a2, b2, t), m3d::Vec2{mix2.x, mix2.y}));

            const m3d::Vec3 a3{p.a.x, p.a.y, p.a.z};
            const m3d::Vec3 b3{p.b.x, p.b.y, p.b.z};
            REQUIRE(nearly_equal(m3d::lerp(a3, b3, t), to_m3d(glm::mix(to_glm(a3), to_glm(b3), t))));

            REQUIRE(nearly_equal(m3d::lerp(p.a, p.b, t), to_m3d(glm::mix(to_glm(p.a), to_glm(p.b), t))));
        }
    }
}
