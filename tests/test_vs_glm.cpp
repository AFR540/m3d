#include <catch2/catch_test_macros.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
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
