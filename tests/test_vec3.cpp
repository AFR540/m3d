#include <catch2/catch_test_macros.hpp>
#include <m3d/vec3.hpp>

TEST_CASE("Operaciones de vectores", "[vec3]")
{
    m3d::Vec3 v = {0.1f, 0.2f, 0.3f};

    REQUIRE(m3d::Vec3{0.1f, 0.2f, 0.3f} == v);
    REQUIRE(m3d::Vec3{0.1f, 0.2f, 0.35f} != v);

    REQUIRE(m3d::nearly_equal(v += v, m3d::Vec3{0.2f, 0.4f, 0.6f}));
    REQUIRE(m3d::nearly_equal(v -= m3d::Vec3{0.1f}, m3d::Vec3{0.1, 0.3f, 0.5f}));

    REQUIRE(m3d::nearly_equal(v *= 2.0f, m3d::Vec3{0.2f, 0.6f, 1.0f}));
    REQUIRE(m3d::nearly_equal(v /= 2.0f, m3d::Vec3{0.1, 0.3f, 0.5f}));
}
