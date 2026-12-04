#include <catch2/catch_test_macros.hpp>
#include <iterator>
#include <m3d/mat4.hpp>

namespace
{
    // Division de perspectiva: de espacio de clip a NDC
    m3d::Vec4 to_ndc(const m3d::Vec4 &clip)
    {
        return {clip.x / clip.w, clip.y / clip.w, clip.z / clip.w, 1.0f};
    }
}

TEST_CASE("Mat4: Construccion matriz", "[mat4]")
{
    m3d::Mat4 m = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    REQUIRE(m.cols[0][0] == 1);
    REQUIRE(m.cols[1][1] == 1);
    REQUIRE(m.cols[2][2] == 1);
    REQUIRE(m.cols[3][3] == 2);
    REQUIRE(m.cols[1][3] == 3);

    m3d::Mat4 identity{};
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (j == i)
            {
                REQUIRE(identity.cols[i][j] == 1.0f);
            }
            else
            {
                REQUIRE(identity.cols[i][j] == 0.0f);
            }
        }
    }

    REQUIRE(m3d::Mat4{} == m3d::identity());
}

TEST_CASE("Mat4: Operaciones matriz", "[mat4]")
{
    m3d::Mat4 m = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Vec4 v = {1, 2, -1, 3};

    m3d::Vec4 rv = {14, -5, 4, 11};
    REQUIRE(m3d::nearly_equal(m * v, rv));

    m3d::Mat4 m2 = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};
    m3d::Mat4 rm = {{16, -3, 8, 9}, {-2, 7, 2, -3}, {-5, 6, 1, -5}, {9, 6, 2, 11}};
    REQUIRE(m3d::nearly_equal(m * m2, rm));
}

TEST_CASE("Mat4: Propiedades matriz", "[mat4]")
{
    m3d::Mat4 A = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Mat4 B = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};
    m3d::Mat4 C = {{1.4f, -3.2f, 0.0f, 1.4f}, {-2.5f, 11.7f, -4.2f, -5.1f}, {-5.0f, 6.0f, 1.2f, -0.5f}, {9.9f, 6.6f, 2.2f, 11.0f}};
    m3d::Vec4 v = {1, 2, -1, 3};

    REQUIRE(nearly_equal((A * B) * C, A * (B * C)));
    REQUIRE(nearly_equal((A * B) * v, A * (B * v)));
    REQUIRE_FALSE(nearly_equal(A * B, B * A));

    REQUIRE(nearly_equal(C, C * m3d::identity()));
    REQUIRE(m3d::identity() * C == C);
}

TEST_CASE("Mat4: Transformaciones matriz", "[mat4]")
{
    constexpr m3d::Vec3 t_factor{1, 2, 3};

    REQUIRE(translate(t_factor) * m3d::Vec4{0, 0, 0, 1} == m3d::Vec4{1, 2, 3, 1});
    REQUIRE(translate(t_factor) * m3d::Vec4{1, 0, 0, 0} == m3d::Vec4{1, 0, 0, 0});
    REQUIRE(translate(t_factor).cols[3] == m3d::Vec4{1, 2, 3, 1});

    constexpr m3d::Vec3 s_factor{2, 3, 4};

    REQUIRE(scale(s_factor) * m3d::Vec4{1, 1, 1, 1} == m3d::Vec4{2, 3, 4, 1});
    REQUIRE(scale(s_factor) * m3d::Vec4{1, 1, 1, 0} == m3d::Vec4{2, 3, 4, 0});
    REQUIRE(scale(m3d::Vec3{1, 1, 1}) == m3d::identity());

    REQUIRE(translate(t_factor) * scale(m3d::Vec3{2, 2, 2}) * m3d::Vec4{1, 0, 0, 1} == m3d::Vec4{3, 2, 3, 1});
    REQUIRE(scale(m3d::Vec3{2, 2, 2}) * translate(t_factor) * m3d::Vec4{1, 0, 0, 1} == m3d::Vec4{4, 4, 6, 1});
    REQUIRE_FALSE(translate(t_factor) * scale(s_factor) == scale(s_factor) * translate(t_factor));
    REQUIRE(translate(m3d::Vec3{1, 2, 3}) * translate(m3d::Vec3{4, 5, 6}) == translate(m3d::Vec3{5, 7, 9}));
    REQUIRE(translate(m3d::Vec3{0, 0, 0}) == m3d::identity());
}

TEST_CASE("Mat4: Rotaciones matriz", "[mat4]")
{
    constexpr m3d::Vec4 p{1, 2, 3, 1};

    REQUIRE(nearly_equal(m3d::rotate_x(m3d::radians(90.0f)) * p, m3d::Vec4{1.0f, -3.0f, 2.0f, 1.0f}));
    REQUIRE(nearly_equal(m3d::rotate_y(m3d::radians(90.0f)) * p, m3d::Vec4{3.0f, 2.0f, -1.0f, 1.0f}));
    REQUIRE(nearly_equal(m3d::rotate_z(m3d::radians(90.0f)) * p, m3d::Vec4{-2.0f, 1.0f, 3.0f, 1.0f}));

    REQUIRE(nearly_equal(m3d::rotate_x(2.0f) * m3d::rotate_x(3.0f), m3d::rotate_x(2.0f + 3.0f)));
    REQUIRE(nearly_equal(m3d::rotate_y(2.0f) * m3d::rotate_y(3.0f), m3d::rotate_y(2.0f + 3.0f)));
    REQUIRE(nearly_equal(m3d::rotate_z(2.0f) * m3d::rotate_z(3.0f), m3d::rotate_z(2.0f + 3.0f)));
}

// Bloqueo de cardan (gimbal lock) con angulos de Euler en el orden
// M = rotate_y(yaw) * rotate_x(pitch) * rotate_z(roll).
// Con pitch = 90 grados, rotate_x lleva el eje z del roll a -y, el mismo eje
// que el yaw pero al reves: el roll resta del yaw y M solo depende de yaw - roll.
// Se pierde un grado de libertad. Ver docs/MATH_NOTES.md.
// Prediccion escrita antes de ejecutar (alumno, 4 dic 2026).
TEST_CASE("Mat4: Gimbal lock con pitch de 90 grados", "[mat4][gimbal]")
{
    const auto euler = [](m3d::f32 yaw_deg, m3d::f32 pitch_deg, m3d::f32 roll_deg)
    {
        return m3d::rotate_y(m3d::radians(yaw_deg)) *
               m3d::rotate_x(m3d::radians(pitch_deg)) *
               m3d::rotate_z(m3d::radians(roll_deg));
    };

    SECTION("pitch 90: dos pares con la misma resta yaw - roll dan la misma matriz")
    {
        // (40, 10) y (70, 40): yaw - roll = 30 en los dos
        REQUIRE(nearly_equal(euler(40, 90, 10), euler(70, 90, 40)));
    }

    SECTION("pitch 90: un par con otra resta da otra matriz")
    {
        // Control: (80, 30) tiene yaw - roll = 50, no 30. Si este REQUIRE pasara
        // con cualquier par, el anterior no demostraria nada.
        REQUIRE_FALSE(nearly_equal(euler(40, 90, 10), euler(80, 90, 30)));
    }

    SECTION("pitch 30: los mismos dos pares ya no coinciden")
    {
        // Lejos de 90 grados el eje del roll no coincide con el del yaw,
        // y los tres angulos son independientes: no hay bloqueo.
        REQUIRE_FALSE(nearly_equal(euler(40, 30, 10), euler(70, 30, 40)));
    }
}

TEST_CASE("Mat4: Determinante matriz", "[mat4]")
{
    m3d::Mat4 A = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};

    REQUIRE(m3d::determinant(A) == -10.0f);
    REQUIRE(m3d::determinant(m3d::identity()) == 1.0f);
    REQUIRE(m3d::determinant(scale(m3d::Vec3{2, 3, 4})) == 24.0f);
    REQUIRE(m3d::determinant(translate(m3d::Vec3{1, 2, 3})) == 1.0f);
    REQUIRE(m3d::nearly_equal(m3d::determinant(m3d::rotate_x(3.0f)), 1.0f));
}

TEST_CASE("Mat4: Traspuesta de una matriz", "[mat4]")
{
    m3d::Mat4 A = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Mat4 A_T = {{1, 2, 0, 3}, {0, 1, 4, -1}, {2, 0, 1, 1}, {-1, 3, 0, 2}};
    m3d::Mat4 B = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};

    REQUIRE(transpose(A) == A_T);
    REQUIRE(transpose(transpose(A)) == A);
    REQUIRE(transpose(m3d::identity()) == m3d::identity());
    REQUIRE(transpose(A * B) == transpose(B) * transpose(A));
    REQUIRE(nearly_equal(m3d::rotate_x(1.5f) * transpose(m3d::rotate_x(1.5f)), m3d::identity()));
}

TEST_CASE("Mat4: Producto vectorial de tres Vec4", "[mat4]")
{
    m3d::Mat4 A = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Vec4 cof_0 = cross(A.cols[1], A.cols[2], A.cols[3]);

    REQUIRE(cof_0 == m3d::Vec4{17, 5, -20, -13});
    REQUIRE(dot(A.cols[0], cof_0) == m3d::determinant(A));
    REQUIRE(dot(A.cols[1], cof_0) == 0.0f);
    REQUIRE(dot(A.cols[2], cof_0) == 0.0f);
    REQUIRE(dot(A.cols[3], cof_0) == 0.0f);
    REQUIRE(cross(A.cols[2], A.cols[1], A.cols[3]) == -cof_0);

    STATIC_REQUIRE(cross(m3d::Vec4{0, 1, 0, 0}, m3d::Vec4{0, 0, 1, 0}, m3d::Vec4{0, 0, 0, 1}) == m3d::Vec4{1, 0, 0, 0});
}

TEST_CASE("Mat4: Inversa de una matriz", "[mat4]")
{
    m3d::Mat4 M = {{1, 0, 2, -1}, {2, 1, 0, 3}, {0, 4, 1, 0}, {3, -1, 1, 2}};
    m3d::Mat4 N = {{2, 1, 0, 4}, {0, -1, 2, 0}, {1, 0, 1, -2}, {0, 3, 1, 1}};

    REQUIRE(m3d::nearly_equal(transpose(inverse(M)).cols[0], m3d::Vec4{-1.7f, -0.5f, 2.0f, 1.3f}));
    REQUIRE(nearly_equal(M * inverse(M), m3d::identity()));
    REQUIRE(nearly_equal(inverse(M) * M, m3d::identity()));
    REQUIRE(m3d::nearly_equal(m3d::determinant(inverse(M)), 1.0f / m3d::determinant(M)));
    REQUIRE(nearly_equal(inverse(inverse(M)), M));
    REQUIRE(nearly_equal(inverse(M * N), inverse(N) * inverse(M)));
    REQUIRE_FALSE(nearly_equal(inverse(M * N), inverse(M) * inverse(N)));

    STATIC_REQUIRE(inverse(m3d::identity()) == m3d::identity());
}

TEST_CASE("Mat4: Look at", "[mat4]")
{
    REQUIRE(look_at(m3d::Vec3{0, 0, 5}, m3d::Vec3{0, 0, 0}, m3d::Vec3{0, 1, 0}) == translate(m3d::Vec3{0, 0, -5}));
    REQUIRE(nearly_equal(look_at(m3d::Vec3{5, 0, 0}, m3d::Vec3{0, 0, 0}, m3d::Vec3{0, 1, 0}), transpose(m3d::rotate_y(m3d::radians(90.0f))) * translate(m3d::Vec3{-5, 0, 0})));
    REQUIRE(m3d::nearly_equal(look_at(m3d::Vec3{5, 0, 0}, m3d::Vec3{0, 0, 0}, m3d::Vec3{0, 1, 0}) * m3d::Vec4{0, 0, 0, 1}, m3d::Vec4{0, 0, -5, 1}));
}

TEST_CASE("Mat4: Propiedades de look at", "[mat4]")
{
    struct Camera
    {
        m3d::Vec3 eye, center, up;
    };
    // Un caso con numeros 3-4-5 y otro sin simetrias, con up no perpendicular a la mirada
    const Camera cameras[] = {
        {{4, 0, 3}, {0, 0, 0}, {0, 1, 0}},
        {{1, 2, 3}, {4, -1, 0}, {0, 1, 0}},
    };

    for (const Camera &c : cameras)
    {
        const m3d::Mat4 V = look_at(c.eye, c.center, c.up);
        const m3d::Vec3 f = normalize(c.center - c.eye);
        const m3d::f32 d = distance(c.eye, c.center);

        // El ojo va al origen y el centro queda delante, en -Z
        REQUIRE(m3d::nearly_equal(V * m3d::Vec4{c.eye, 1}, m3d::Vec4{0, 0, 0, 1}));
        REQUIRE(m3d::nearly_equal(V * m3d::Vec4{c.center, 1}, m3d::Vec4{0, 0, -d, 1}));

        // La mirada es una direccion: va a -Z sin que actue la traslacion
        REQUIRE(m3d::nearly_equal(V * m3d::Vec4{f, 0}, m3d::Vec4{0, 0, -1, 0}));

        // up no tiene por que ser perpendicular a f: solo se exige que no se tuerza ni quede boca abajo
        const m3d::Vec4 up_view = V * m3d::Vec4{c.up, 0};
        REQUIRE(m3d::nearly_equal(up_view.x, 0.0f));
        REQUIRE(up_view.y > 0.0f);

        // +1 y no -1: una base con f en lugar de -f seria ortogonal pero con reflexion
        REQUIRE(m3d::nearly_equal(m3d::determinant(V), 1.0f));

        // La inversa de la vista es la colocacion de la camara
        REQUIRE(m3d::nearly_equal(inverse(V) * m3d::Vec4{0, 0, 0, 1}, m3d::Vec4{c.eye, 1}));
    }
}

TEST_CASE("Mat4: Perspective", "[mat4]")
{
    const m3d::Vec4 P{2.0f, 1.0f, -2.0f, 1.0f};
    const m3d::Vec4 P_perspective = m3d::perspective(m3d::radians(90.0f), 2.0f, 1.0f, 100.0f) * P;

    REQUIRE(nearly_equal(P_perspective, m3d::Vec4{1.0f, 1.0f, 1.01010101f, 2.0f}));

    const m3d::Vec3 P_3{2.0f, 1.0f, -2.0f};
    const m3d::Vec4 points[] = {
        {P_3, 1.0f},
        {P_3 * 2, 1.0f},
        {P_3 * 3, 1.0f},
        {P_3 * 4, 1.0f}};

    const m3d::f32 x_ndc = P_perspective.x / P_perspective.w;
    const m3d::f32 y_ndc = P_perspective.y / P_perspective.w;

    for (const m3d::Vec4 &p : points)
    {
        const m3d::Vec4 p_prima = m3d::perspective(m3d::radians(90.0f), 2.0f, 1.0f, 100.0f) * p;

        REQUIRE(m3d::nearly_equal(p_prima.w, -p.z));
        REQUIRE(m3d::nearly_equal(p_prima.x / p_prima.w, x_ndc));
        REQUIRE(m3d::nearly_equal(p_prima.y / p_prima.w, y_ndc));
    }

    // Puntos consecutivos del rayo: en clip x e y aun son distintas, la division por w las iguala.
    // La profundidad no se iguala: z_ndc crece con la distancia
    const m3d::Mat4 proj = m3d::perspective(m3d::radians(90.0f), 2.0f, 1.0f, 100.0f);
    for (std::size_t i = 1; i < std::size(points); ++i)
    {
        const m3d::Vec4 near_clip = proj * points[i - 1];
        const m3d::Vec4 far_clip = proj * points[i];

        REQUIRE_FALSE(m3d::nearly_equal(near_clip.x, far_clip.x));
        REQUIRE_FALSE(m3d::nearly_equal(near_clip.y, far_clip.y));
        REQUIRE(to_ndc(near_clip).z < to_ndc(far_clip).z);
    }
}

TEST_CASE("Mat4: Planos near y far de perspective", "[mat4]")
{
    // Valores sin simetrias: tan(30) no es exacta y aspect distinto de 1
    const m3d::f32 n = 0.5f;
    const m3d::f32 f = 50.0f;
    const m3d::Mat4 proj = m3d::perspective(m3d::radians(60.0f), 1.5f, n, f);

    // Sobre el eje: near va a z = 0 y far a z = 1
    REQUIRE(m3d::nearly_equal(to_ndc(proj * m3d::Vec4{0, 0, -n, 1}).z, 0.0f));
    REQUIRE(m3d::nearly_equal(to_ndc(proj * m3d::Vec4{0, 0, -f, 1}).z, 1.0f));

    // Fuera del eje la profundidad es la misma: los planos no quedan inclinados
    REQUIRE(m3d::nearly_equal(to_ndc(proj * m3d::Vec4{0.2f, -0.1f, -n, 1}).z, 0.0f));
    REQUIRE(m3d::nearly_equal(to_ndc(proj * m3d::Vec4{10.0f, 5.0f, -f, 1}).z, 1.0f));
}

TEST_CASE("Mat4: Vertices del frustum", "[mat4]")
{
    const m3d::f32 fov_y = m3d::radians(60.0f);
    const m3d::f32 aspect = 1.5f;
    const m3d::f32 n = 0.5f;
    const m3d::f32 f = 50.0f;
    const m3d::Mat4 proj = m3d::perspective(fov_y, aspect, n, f);

    struct Plane
    {
        m3d::f32 distance, z_ndc;
    };
    const Plane planes[] = {{n, 0.0f}, {f, 1.0f}};
    const m3d::f32 signs[] = {-1.0f, 1.0f};

    for (const Plane &plane : planes)
    {
        // Semialtura y semianchura del frustum a esa distancia
        const m3d::f32 h = plane.distance * std::tan(fov_y / 2.0f);
        const m3d::f32 w = aspect * h;

        for (const m3d::f32 sx : signs)
        {
            for (const m3d::f32 sy : signs)
            {
                const m3d::Vec4 clip = proj * m3d::Vec4{sx * w, sy * h, -plane.distance, 1};

                // w de clip es la distancia al vertice, no 1
                REQUIRE(m3d::nearly_equal(clip.w, plane.distance));
                REQUIRE(m3d::nearly_equal(to_ndc(clip), m3d::Vec4{sx, sy, plane.z_ndc, 1}));
            }
        }
    }
}

TEST_CASE("Mat4: Orthographic", "[mat4]")
{
    // Caja canonica: x e y ya estan en [-1, 1] y z en [0, 1] mirando a -Z, asi que solo invierte z
    STATIC_REQUIRE(m3d::orthographic(-1, 1, -1, 1, 0, 1) == m3d::scale(m3d::Vec3{1, 1, -1}));

    // Caja sin simetrias y con near negativo: empieza detras de la camara, y en ortografica es valido
    const m3d::f32 l = 2.0f, r = 6.0f, b = -1.0f, t = 3.0f, n = -2.0f, f = 8.0f;
    const m3d::Mat4 proj = m3d::orthographic(l, r, b, t, n, f);

    // Los ocho vertices de la caja van a las esquinas del cubo de NDC, y w sigue valiendo 1
    struct Corner
    {
        m3d::f32 x, y, z;
        m3d::Vec4 ndc;
    };
    const Corner corners[] = {
        {l, b, -n, {-1, -1, 0, 1}},
        {r, b, -n, {1, -1, 0, 1}},
        {l, t, -n, {-1, 1, 0, 1}},
        {r, t, -n, {1, 1, 0, 1}},
        {l, b, -f, {-1, -1, 1, 1}},
        {r, b, -f, {1, -1, 1, 1}},
        {l, t, -f, {-1, 1, 1, 1}},
        {r, t, -f, {1, 1, 1, 1}},
    };

    for (const Corner &c : corners)
    {
        REQUIRE(m3d::nearly_equal(proj * m3d::Vec4{c.x, c.y, c.z, 1}, c.ndc));
    }

    // Profundidad lineal: el centro de la caja va al centro del cubo, con z_ndc = 0.5
    const m3d::Vec4 center{(l + r) / 2.0f, (b + t) / 2.0f, -(n + f) / 2.0f, 1};
    REQUIRE(m3d::nearly_equal(proj * center, m3d::Vec4{0, 0, 0.5f, 1}));
}
