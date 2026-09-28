#include <catch2/catch_test_macros.hpp>
#include <m3d/core.hpp>

TEST_CASE("Conversiones de tipos", "[core]")
{
    float epsilon = 0.00001f;

    REQUIRE(m3d::nearly_equal(0.1f + 0.2f, 0.3f, epsilon));
    REQUIRE(m3d::nearly_equal(m3d::radians(180.0f), m3d::kPi, epsilon));
    REQUIRE(m3d::nearly_equal(m3d::degrees(m3d::kPi), 180.0f, epsilon));
    REQUIRE(m3d::nearly_equal(m3d::radians(2.0f * 180.0f), m3d::kTwoPi, epsilon));
    REQUIRE(m3d::nearly_equal(m3d::degrees(m3d::kTwoPi), 360.0f, epsilon));

    REQUIRE(m3d::absolute(2.0f) == 2.0f);
    REQUIRE(m3d::absolute(0.0f) == 0.0f);
    REQUIRE(m3d::absolute(-0.0f) == 0.0f);
    REQUIRE(m3d::absolute(-0.0f) == -0.0f);
    REQUIRE(m3d::absolute(-2.0f) == 2.0f);

    REQUIRE(m3d::nearly_equal(m3d::power(2.0f, 2), 4.0f));
    REQUIRE(m3d::nearly_equal(m3d::power(2.0f, 3), 8.0f));
    REQUIRE(m3d::nearly_equal(m3d::power(2.0f, 4), 16.0f));
    REQUIRE(m3d::nearly_equal(m3d::power(2.0f, 0), 1.0f));
    REQUIRE(m3d::nearly_equal(m3d::power(10.0f, 2), 100.0f));
    REQUIRE(m3d::nearly_equal(m3d::power(5.0f, 3), 125.0f));
}
