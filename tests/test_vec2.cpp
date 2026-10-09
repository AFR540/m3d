#include <catch2/catch_test_macros.hpp>
#include <m3d/vec2.hpp>

TEST_CASE("Operaciones de vectores", "[vec2]")
{
    m3d::Vec2 v = {0.1f, 0.2f};

    REQUIRE(m3d::Vec2{} == m3d::Vec2{0});
    REQUIRE(m3d::Vec2{2.0f} == m3d::Vec2{2.0f, 2.0f});

    REQUIRE(v[0] == 0.1f);
    REQUIRE(v[1] == 0.2f);

    v[1] = 2.0f;
    REQUIRE(v.y == 2.0f);
    v[1] = 0.2f;

    const m3d::Vec2 &cv = v;
    REQUIRE(cv[0] == 0.1f);
    REQUIRE(cv[1] == 0.2f);

    REQUIRE(m3d::Vec2{0.1f, 0.2f} == v);
    REQUIRE(m3d::Vec2{0.1f, 0.25f} != v);

    REQUIRE(m3d::nearly_equal(v += v, m3d::Vec2{0.2f, 0.4f}));
    REQUIRE(m3d::nearly_equal(v -= m3d::Vec2{0.1f}, m3d::Vec2{0.1f, 0.3f}));

    REQUIRE(m3d::nearly_equal(v *= 2.0f, m3d::Vec2{0.2f, 0.6f}));
    REQUIRE(m3d::nearly_equal(v /= 2.0f, m3d::Vec2{0.1f, 0.3f}));
}

TEST_CASE("dot product", "[vec2]")
{
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec2{1.0f, 0.0f}, m3d::Vec2{0.0f, 1.0f}), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(m3d::Vec2{1.0f, 2.0f}, m3d::Vec2{4.0f, -5.0f}), -6.0f));

    m3d::Vec2 v = {1.0f, 2.0f};
    m3d::Vec2 v2 = {2.0f, -1.0f};
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v2), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::dot(v, v), 5.0f));
}

TEST_CASE("Longitud y longitud al cuadrado", "[vec2]")
{
    m3d::Vec2 v = {1.0f, 2.0f};
    m3d::Vec2 v2 = {2.0f, -1.0f};

    REQUIRE(m3d::nearly_equal(m3d::length_squared(v), m3d::dot(v, v)));
    REQUIRE(m3d::nearly_equal(m3d::length_squared(v2), m3d::dot(v2, v2)));

    REQUIRE(m3d::nearly_equal(m3d::length(v), std::sqrt(5.0f)));
    REQUIRE(m3d::nearly_equal(m3d::length(v2), std::sqrt(5.0f)));
}

TEST_CASE("normalize gives unit length", "[vec2]")
{
    REQUIRE(m3d::nearly_equal(m3d::length(m3d::normalize(m3d::Vec2{3.0f, 4.0f})), 1.0f));

    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec2{0.0f, 3.0f}), m3d::Vec2{0.0f, 1.0f}));
    REQUIRE(m3d::nearly_equal(m3d::normalize(m3d::Vec2{3.0f, 4.0f}), m3d::Vec2{0.6f, 0.8f}));
}

TEST_CASE("perp_dot de la base", "[vec2]")
{
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{1.0f, 0.0f}, m3d::Vec2{0.0f, 1.0f}), 1.0f));  // y a la izquierda de x
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{0.0f, 1.0f}, m3d::Vec2{1.0f, 0.0f}), -1.0f)); // x a la derecha de y
}

TEST_CASE("perp_dot es anticonmutativo", "[vec2]")
{
    m3d::Vec2 a{1.0f, 2.0f}, b{4.0f, 5.0f};
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(a, b), -3.0f));
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(a, b), -m3d::perp_dot(b, a)));
}

TEST_CASE("perp_dot de paralelos es nulo", "[vec2]")
{
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{2.0f, 0.0f}, m3d::Vec2{5.0f, 0.0f}), 0.0f));
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{1.0f, 2.0f}, m3d::Vec2{-2.0f, -4.0f}), 0.0f));
}

TEST_CASE("perp_dot es el area del paralelogramo con signo", "[vec2]")
{
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{1.0f, 2.0f}, m3d::Vec2{2.0f, -1.0f}), -5.0f));
    REQUIRE(m3d::nearly_equal(m3d::perp_dot(m3d::Vec2{3.0f, 0.0f}, m3d::Vec2{1.0f, 2.0f}), 6.0f)); // base 3, altura 2
}

TEST_CASE("reflect off a line", "[vec2]")
{
    m3d::Vec2 r = m3d::reflect({1.0f, -1.0f}, {0.0f, 1.0f});
    REQUIRE(m3d::nearly_equal(r, {1.0f, 1.0f}));

    // Normal (1,1)/sqrt(2): reflejar respecto de la recta y = -x lleva (a, b) a (-b, -a)
    m3d::Vec2 n = m3d::normalize({1.0f, 1.0f});
    r = m3d::reflect({2.0f, 1.0f}, n);
    REQUIRE(m3d::nearly_equal(r, {-1.0f, -2.0f}));
    REQUIRE(m3d::nearly_equal(m3d::length(r), m3d::length({2.0f, 1.0f})));
    REQUIRE(m3d::nearly_equal(m3d::reflect({2.0f, 1.0f}, -n), r));
}

TEST_CASE("distance between points", "[vec2]")
{
    m3d::Vec2 a = {1.0f, 2.0f};
    m3d::Vec2 b = {-3.0f, 2.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 4.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));

    b = {4.0f, 6.0f};
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), 5.0f));
    REQUIRE(m3d::nearly_equal(m3d::distance(a, b), m3d::distance(b, a)));
}

TEST_CASE("Operadores libres", "[vec2]")
{
    m3d::Vec2 v = {1.0f, 2.0f};
    m3d::Vec2 v2 = {4.0f, 6.0f};
    m3d::Vec2 aux = v + v2;
    REQUIRE(m3d::nearly_equal({5.0f, 8.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 + v, v + v2));

    aux = v - v2;
    REQUIRE(m3d::nearly_equal({-3.0f, -4.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 - v, (v - v2)) == false);

    m3d::Vec2 aux_neg = -aux;
    REQUIRE(m3d::nearly_equal(aux_neg, v2 - v));

    aux = v * 2.0f;
    REQUIRE(m3d::nearly_equal({2.0f, 4.0f}, aux));
    REQUIRE(m3d::nearly_equal(v2 * 2.0f, 2.0f * v2));

    aux = v / 2.0f;
    REQUIRE(m3d::nearly_equal({0.5f, 1.0f}, aux));
}

TEST_CASE("Operadores evaluables en compilacion", "[vec2]")
{
    constexpr m3d::Vec2 a{1.0f, 2.0f};
    constexpr m3d::Vec2 b{4.0f, 6.0f};

    STATIC_REQUIRE(a + b == m3d::Vec2{5.0f, 8.0f});
    STATIC_REQUIRE(2.0f * a == m3d::Vec2{2.0f, 4.0f});
    STATIC_REQUIRE(m3d::dot(a, b) == 16.0f);
    STATIC_REQUIRE(m3d::perp_dot(a, b) == -2.0f);
}

TEST_CASE("min and max functions", "[vec2]")
{
    m3d::Vec2 a = {1.0f, 4.0f};
    m3d::Vec2 b = {2.0f, 2.0f};

    REQUIRE(m3d::nearly_equal(m3d::min(a, b), m3d::Vec2{1.0f, 2.0f}));
    REQUIRE(m3d::nearly_equal(m3d::max(a, b), m3d::Vec2{2.0f, 4.0f}));
}
