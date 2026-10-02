#include <catch2/catch_test_macros.hpp>
#include <m3d/vec3.hpp>

TEST_CASE("Operaciones de vectores", "[vec3]")
{
    m3d::Vec3 v = {0.1f, 0.2f, 0.3f};

    REQUIRE(m3d::Vec3{} == m3d::Vec3{0});
    REQUIRE(m3d::Vec3{2.0f} == m3d::Vec3{2.0f, 2.0f, 2.0f});

    REQUIRE(v[0] == 0.1f);
    REQUIRE(v[1] == 0.2f);
    REQUIRE(v[2] == 0.3f);

    v[1] = 2.0f;
    REQUIRE(v.y == 2.0f);
    v[1] = 0.2f;

    const m3d::Vec3 &cv = v;
    REQUIRE(cv[0] == 0.1f);
    REQUIRE(cv[1] == 0.2f);
    REQUIRE(cv[2] == 0.3f);

    REQUIRE(m3d::Vec3{0.1f, 0.2f, 0.3f} == v);
    REQUIRE(m3d::Vec3{0.1f, 0.2f, 0.35f} != v);

    REQUIRE(m3d::nearly_equal(v += v, m3d::Vec3{0.2f, 0.4f, 0.6f}));
    REQUIRE(m3d::nearly_equal(v -= m3d::Vec3{0.1f}, m3d::Vec3{0.1f, 0.3f, 0.5f}));

    REQUIRE(m3d::nearly_equal(v *= 2.0f, m3d::Vec3{0.2f, 0.6f, 1.0f}));
    REQUIRE(m3d::nearly_equal(v /= 2.0f, m3d::Vec3{0.1f, 0.3f, 0.5f}));
}

TEST_CASE("dot product", "[vec3]")
{
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec3{1.0f, 0.0f, 0.0f}, m3d::Vec3{0.0f, 1.0f, 0.0f}), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec3{1.0f, 2.0f, 3.0f}, m3d::Vec3{4.0f, -5.0f, 6.0f}), 12.0f));

    m3d::Vec3 v = {1.0f, 2.0f, 0.0f};
    m3d::Vec3 v2 = {2.0f, -1.0f, 0.0f};
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v2), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v), 5.0f));
}

TEST_CASE("Longitud y longitud al cuadrado", "[vec3]")
{
    m3d::Vec3 v = {1.0f, 2.0f, 0.0f};
    m3d::Vec3 v2 = {2.0f, -1.0f, 0.0f};

    REQUIRE(m3d::nearly_equal(m3d::length_squared(v), m3d::dot(v, v)));
    REQUIRE(m3d::nearly_equal(m3d::length_squared(v2), m3d::dot(v2, v2)));

    REQUIRE(m3d::nearly_equal(m3d::length(v), std::sqrt(5.0f)));
    REQUIRE(m3d::nearly_equal(m3d::length(v2), std::sqrt(5.0f)));
}

TEST_CASE("normalize gives unit length", "[vec3]")
{
    REQUIRE(m3d::nearly_equal(m3d::length(m3d::normalize(m3d::Vec3{3.0f, 4.0f, 0.0f})), 1.0f));

    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec3{0.0f, 3.0f, 0.0f}), m3d::Vec3{0.0f, 1.0f, 0.0f}));
    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec3{3.0f, 4.0f, 0.0f}), m3d::Vec3{0.6f, 0.8f, 0.0f}));
}

TEST_CASE("cross product is anticommutative", "[vec3]")
{
    m3d::Vec3 a{1.0f, 2.0f, 3.0f}, b{4.0f, 5.0f, 6.0f};
    REQUIRE(m3d::nearly_equal(m3d::cross(a, b).x, -m3d::cross(b, a).x));
}

TEST_CASE("cross of basis vectors", "[vec3]")
{
    REQUIRE(m3d::nearly_equal(m3d::cross(m3d::Vec3{1.0f, 0.0f, 0.0f}, m3d::Vec3{0.0f, 1.0f, 0.0f}).z, 1.0f)); // dextrogiro
    REQUIRE(m3d::nearly_equal(m3d::cross(m3d::Vec3{1.0f, 0.0f, 0.0f}, m3d::Vec3{0.0f, 1.0f, 0.0f}), m3d::Vec3{0.0f, 0.0f, 1.0f}));
}

TEST_CASE("Producto vectorial de paralelos es nulo", "[vec3]")
{
    REQUIRE(m3d::nearly_equal(m3d::cross(m3d::Vec3{2.0f, 0.0f, 0.0f}, m3d::Vec3{5.0f, 0.0f, 0.0f}), m3d::Vec3{}));
}

TEST_CASE("Producto vectorial perpendicular a ambos", "[vec3]")
{
    m3d::Vec3 a = {1.0f, 2.0f, 3.0f};
    m3d::Vec3 b = {4.0f, 5.0f, 6.0f};
    m3d::Vec3 c = m3d::cross(a, b);
    REQUIRE(m3d::nearly_equal(m3d::dot(c, a), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(c, b), 0.0f));
}

TEST_CASE("reflect off a plane", "[vec3]")
{
    m3d::Vec3 r = m3d::reflect({1.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
    REQUIRE(m3d::nearly_equal(r.y, 1.0f));

    r = m3d::reflect({1.0f, -1.0f, 0.0f}, m3d::normalize({1.0f, 2.0f, 0.0f}));
    REQUIRE(m3d::nearly_equal(r, {7.0f / 5.0f, -1.0f / 5.0f, 0.0f}));
}

TEST_CASE("distance between points", "[vec3]")
{
    m3d::Vec3 a = {1.0f, 2.0f, 0.0f};
    m3d::Vec3 b = {-3.0f, 2.0f, 0.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 4.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));

    a = {1.0f, 2.0f, 3.0f};
    b = {4.0f, 6.0f, 3.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 5.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));
}

TEST_CASE("Operadores libres", "[vec3]")
{
    m3d::Vec3 v = {1.0f, 2.0f, 3.0f};
    m3d::Vec3 v2 = {4.0f, 5.0f, 6.0f};
    m3d::Vec3 aux = v + v2;
    REQUIRE(m3d::nearly_equal({5.0f, 7.0f, 9.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 + v, v + v2));

    aux = v - v2;
    REQUIRE(m3d::nearly_equal({-3.0f, -3.0f, -3.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 - v, (v - v2)) == false);

    m3d::Vec3 aux_neg = -aux;
    REQUIRE(m3d::nearly_equal(aux_neg, v2 - v));

    aux = v * 2.0f;
    REQUIRE(m3d::nearly_equal({2.0f, 4.0f, 6.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 * 2.0f, 2.0f * v2));

    aux = v / 2.0f;
    REQUIRE(m3d::nearly_equal({0.5f, 1.0f, 1.5f}, aux));
}

TEST_CASE("Operadores evaluables en compilacion", "[vec3]")
{
    constexpr m3d::Vec3 a{1.0f, 2.0f, 3.0f};
    constexpr m3d::Vec3 b{4.0f, 5.0f, 6.0f};

    STATIC_REQUIRE(a + b == m3d::Vec3{5.0f, 7.0f, 9.0f});
    STATIC_REQUIRE(2.0f * a == m3d::Vec3{2.0f, 4.0f, 6.0f});
}

TEST_CASE("min and max functions", "[vec3]")
{
    m3d::Vec3 a = {1.0f, 4.0f, 3.0f};
    m3d::Vec3 b = {2.0f, 2.0f, 5.0f};

    m3d::Vec3 minVec = m3d::min(a, b);
    REQUIRE(m3d::nearly_equal(minVec, m3d::Vec3{1.0f, 2.0f, 3.0f}));

    m3d::Vec3 maxVec = m3d::max(a, b);
    REQUIRE(m3d::nearly_equal(maxVec, m3d::Vec3{2.0f, 4.0f, 5.0f}));
}
