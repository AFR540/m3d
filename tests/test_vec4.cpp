#include <catch2/catch_test_macros.hpp>
#include <m3d/vec4.hpp>

TEST_CASE("Operaciones de vectores", "[vec4]")
{
    m3d::Vec4 v = {0.1f, 0.2f, 0.3f, 0.4f};

    REQUIRE(m3d::Vec4{} == m3d::Vec4{0});
    REQUIRE(m3d::Vec4{2.0f} == m3d::Vec4{2.0f, 2.0f, 2.0f, 2.0f});

    REQUIRE(v[0] == 0.1f);
    REQUIRE(v[1] == 0.2f);
    REQUIRE(v[2] == 0.3f);
    REQUIRE(v[3] == 0.4f);

    v[3] = 2.0f;
    REQUIRE(v.w == 2.0f);
    v[3] = 0.4f;

    const m3d::Vec4 &cv = v;
    REQUIRE(cv[0] == 0.1f);
    REQUIRE(cv[1] == 0.2f);
    REQUIRE(cv[2] == 0.3f);
    REQUIRE(cv[3] == 0.4f);

    REQUIRE(m3d::Vec4{0.1f, 0.2f, 0.3f, 0.4f} == v);
    REQUIRE(m3d::Vec4{0.1f, 0.2f, 0.3f, 0.45f} != v);

    REQUIRE(m3d::nearly_equal(v += v, m3d::Vec4{0.2f, 0.4f, 0.6f, 0.8f}));
    REQUIRE(m3d::nearly_equal(v -= m3d::Vec4{0.1f}, m3d::Vec4{0.1f, 0.3f, 0.5f, 0.7f}));

    REQUIRE(m3d::nearly_equal(v *= 2.0f, m3d::Vec4{0.2f, 0.6f, 1.0f, 1.4f}));
    REQUIRE(m3d::nearly_equal(v /= 2.0f, m3d::Vec4{0.1f, 0.3f, 0.5f, 0.7f}));
}

TEST_CASE("Construccion desde Vec3", "[vec4]")
{
    m3d::Vec3 p = {1.0f, 2.0f, 3.0f};
    REQUIRE(m3d::Vec4{p, 1.0f} == m3d::Vec4{1.0f, 2.0f, 3.0f, 1.0f}); // punto
    REQUIRE(m3d::Vec4{p, 0.0f} == m3d::Vec4{1.0f, 2.0f, 3.0f, 0.0f}); // direccion
}

TEST_CASE("dot product", "[vec4]")
{
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec4{1.0f, 0.0f, 0.0f, 0.0f}, m3d::Vec4{0.0f, 0.0f, 0.0f, 1.0f}), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec4{1.0f, 2.0f, 3.0f, 4.0f}, m3d::Vec4{5.0f, -6.0f, 7.0f, -8.0f}), -18.0f));

    m3d::Vec4 v = {1.0f, 2.0f, 3.0f, 4.0f};
    m3d::Vec4 v2 = {2.0f, -1.0f, 4.0f, -3.0f};
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v2), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v), 30.0f));
}

TEST_CASE("Longitud y longitud al cuadrado", "[vec4]")
{
    m3d::Vec4 v = {1.0f, 2.0f, 3.0f, 4.0f};
    m3d::Vec4 v2 = {2.0f, -1.0f, 4.0f, -3.0f};

    REQUIRE(m3d::nearly_equal(m3d::length_squared(v), m3d::dot(v, v)));
    REQUIRE(m3d::nearly_equal(m3d::length_squared(v2), m3d::dot(v2, v2)));

    REQUIRE(m3d::nearly_equal(m3d::length(v), std::sqrt(30.0f)));
    REQUIRE(m3d::nearly_equal(m3d::length(v2), std::sqrt(30.0f)));

    // Una direccion (w = 0) mide lo mismo que en 3D; la w cuenta si no es 0
    REQUIRE(m3d::nearly_equal(m3d::length(m3d::Vec4{3.0f, 4.0f, 0.0f, 0.0f}), 5.0f));
    REQUIRE(m3d::nearly_equal(m3d::length(m3d::Vec4{0.0f, 0.0f, 0.0f, 2.0f}), 2.0f));
}

TEST_CASE("normalize gives unit length", "[vec4]")
{
    REQUIRE(m3d::nearly_equal(m3d::length(m3d::normalize(m3d::Vec4{1.0f, 2.0f, 3.0f, 4.0f})), 1.0f));

    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec4{0.0f, 0.0f, 0.0f, 5.0f}), m3d::Vec4{0.0f, 0.0f, 0.0f, 1.0f}));
    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec4{1.0f, 1.0f, 1.0f, 1.0f}), m3d::Vec4{0.5f}));
}

TEST_CASE("reflect off a hyperplane", "[vec4]")
{
    m3d::Vec4 r = m3d::reflect({1.0f, -1.0f, 3.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f});
    REQUIRE(m3d::nearly_equal(r, {1.0f, 1.0f, 3.0f, 0.0f}));

    // n = (1,1,1,1)/2, dot(n, v) = 5, 2*dot*n = (5,5,5,5)
    m3d::Vec4 v = {1.0f, 2.0f, 3.0f, 4.0f};
    m3d::Vec4 n = m3d::normalize({1.0f, 1.0f, 1.0f, 1.0f});
    r = m3d::reflect(v, n);
    REQUIRE(m3d::nearly_equal(r, {-4.0f, -3.0f, -2.0f, -1.0f}));
    REQUIRE(m3d::nearly_equal(m3d::length(r), m3d::length(v)));
    REQUIRE(m3d::nearly_equal(m3d::reflect(v, -n), r));
}

TEST_CASE("distance between points", "[vec4]")
{
    // Dos puntos (w = 1): las w se anulan y queda la distancia 3D
    m3d::Vec4 a = {1.0f, 2.0f, 3.0f, 1.0f};
    m3d::Vec4 b = {4.0f, 6.0f, 3.0f, 1.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 5.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));

    a = {0.0f, 0.0f, 0.0f, 0.0f};
    b = {0.0f, 0.0f, 0.0f, 3.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 3.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));
}

TEST_CASE("Operadores libres", "[vec4]")
{
    m3d::Vec4 v = {1.0f, 2.0f, 3.0f, 4.0f};
    m3d::Vec4 v2 = {5.0f, 6.0f, 7.0f, 8.0f};
    m3d::Vec4 aux = v + v2;
    REQUIRE(m3d::nearly_equal({6.0f, 8.0f, 10.0f, 12.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 + v, v + v2));

    aux = v - v2;
    REQUIRE(m3d::nearly_equal({-4.0f, -4.0f, -4.0f, -4.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 - v, (v - v2)) == false);

    m3d::Vec4 aux_neg = -aux;
    REQUIRE(m3d::nearly_equal(aux_neg, v2 - v));

    aux = v * 2.0f;
    REQUIRE(m3d::nearly_equal({2.0f, 4.0f, 6.0f, 8.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 * 2.0f, 2.0f * v2));

    aux = v / 2.0f;
    REQUIRE(m3d::nearly_equal({0.5f, 1.0f, 1.5f, 2.0f}, aux));
}

TEST_CASE("Operadores evaluables en compilacion", "[vec4]")
{
    constexpr m3d::Vec4 a{1.0f, 2.0f, 3.0f, 4.0f};
    constexpr m3d::Vec4 b{5.0f, 6.0f, 7.0f, 8.0f};

    STATIC_REQUIRE(a + b == m3d::Vec4{6.0f, 8.0f, 10.0f, 12.0f});
    STATIC_REQUIRE(2.0f * a == m3d::Vec4{2.0f, 4.0f, 6.0f, 8.0f});
    STATIC_REQUIRE(m3d::dot(a, b) == 70.0f);
    STATIC_REQUIRE(m3d::Vec4{m3d::Vec3{1.0f, 2.0f, 3.0f}, 1.0f} == m3d::Vec4{1.0f, 2.0f, 3.0f, 1.0f});
}

TEST_CASE("min and max functions", "[vec4]")
{
    m3d::Vec4 a = {1.0f, 4.0f, 3.0f, 8.0f};
    m3d::Vec4 b = {2.0f, 2.0f, 5.0f, 6.0f};

    REQUIRE(m3d::nearly_equal(m3d::min(a, b), m3d::Vec4{1.0f, 2.0f, 3.0f, 6.0f}));
    REQUIRE(m3d::nearly_equal(m3d::max(a, b), m3d::Vec4{2.0f, 4.0f, 5.0f, 8.0f}));
}

TEST_CASE("Quitar componente de vector", "[vec4]")
{
    m3d::Vec4 v = {1.0f, 4.0f, 3.0f, 8.0f};

    REQUIRE(remove_component(v, 0) == m3d::Vec3{4.0f, 3.0f, 8.0f});
    REQUIRE(remove_component(v, 1) == m3d::Vec3{1.0f, 3.0f, 8.0f});
    REQUIRE(remove_component(v, 2) == m3d::Vec3{1.0f, 4.0f, 8.0f});
    REQUIRE(remove_component(v, 3) == m3d::Vec3{1.0f, 4.0f, 3.0f});
}
